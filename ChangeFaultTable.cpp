#include "ChangeFaultTable.h"
#include "ui_ChangeFaultTable.h"
#include<QTimer>
#include <QEvent>
#include <QGroupBox>


ChangeFaultTable::ChangeFaultTable(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ChangeFaultTable)
{
    ui->setupUi(this);
    initFaultTable();
    if(initDatabase()){
        initComboBoxData();
        initSignalSlots();
        filterFaultData("", "","");
    }
//    ui->groupBox_4->hide();
    ui->groupBox_6->hide();
    ui->groupBox_7->hide();

}

ChangeFaultTable::~ChangeFaultTable()
{
    delete ui;
}

void ChangeFaultTable::on_commitbutton_clicked()
{
    // 1. 获取界面输入的内容 (替换成你的输入框控件名！！！)
    QString vehicleName = ui->leVehicleName->text();    // leVehicleName = 车型输入框
    QString equipmentName = ui->leEquipmentName->text();// leEquipmentName = 设备输入框
    QString faultPhenomenon = ui->leFaultPhenomenon->text();// leFaultPhenomenon = 故障现象输入框

    // 2. 执行新增逻辑：先新增车型 → 再新增设备
    bool isVehicleOk = addVehicle(vehicleName);
    // 即使车型已存在，也继续新增设备（兼容：给已有车型加新设备）
    bool isEquipOk = addEquipment(vehicleName, equipmentName, faultPhenomenon);

    // 3. 新增成功后：自动刷新下拉框+清空输入框，体验优化
    if (isVehicleOk || isEquipOk) {
        initComboBoxData(); // 刷新车型/设备下拉框，新增的数据立刻显示
        ui->leVehicleName->clear();
        ui->leEquipmentName->clear();
        ui->leFaultPhenomenon->clear();
        // 弹窗提示成功
        QMessageBox::information(this, "新增成功", "车型/设备新增完成！下拉框已自动刷新~");
    } else {
        QMessageBox::warning(this, "新增失败", "车型/设备新增失败，请检查输入内容或日志！");
    }
}

void ChangeFaultTable::on_pushButton_clicked()
{
    // 1. 获取界面数据
    QString vehicle = ui->cboVehicle->currentText();
    QString equipment = ui->cboEquipment->currentText();
    QString partName = ui->lePartName->text().trimmed();
    QString faultReason = ui->leFaultReason->text().trimmed();
    QString repairSuggest = ui->leRepairSuggest->text().trimmed();

    // 2. 处理概率输入（转换为整数）
    bool ok;
    int probability = ui->leProbability->text().toInt(&ok);
    if (!ok || probability < 0 || probability > 100) {
        QMessageBox::warning(this, "输入错误", "故障概率必须是 0 到 100 之间的整数！");
        return;
    }

    // 3. 校验是否选择了车型和设备
    if (vehicle == "请选择车型") {
        QMessageBox::warning(this, "提示", "请先选择车型！");
        return;
    }
    if (equipment == "请选择设备") {
        QMessageBox::warning(this, "提示", "请先选择设备！");
        return;
    }

    // 4. 调用插入函数
    bool success = addFaultPart(vehicle, equipment, partName, faultReason, repairSuggest, probability);

    if (success) {
        QMessageBox::information(this, "成功", "故障零件数据保存成功！");

        // 5. 成功后刷新表格，让用户立刻看到新数据
        filterFaultData(vehicle, equipment, ""); // 刷新当前筛选条件下的表格

        // 6. 清空输入框
        ui->lePartName->clear();
        ui->leFaultReason->clear();
        ui->leRepairSuggest->clear();
        ui->leProbability->clear();
    } else {
        QMessageBox::critical(this, "失败", "数据保存失败，请查看日志。");
    }
}

bool ChangeFaultTable::addFaultPart(const QString &vehicleName, const QString &equipmentName, const QString &partName, const QString &faultReason, const QString &repairSuggest, int faultProbability)
{
    // 1. 前置校验
    if (!m_dbInstance || !m_dbInstance->openConnection()) {
        qCritical() << "[新增零件] 数据库未连接！";
        return false;
    }

    // 非空校验
    if (vehicleName.isEmpty() || equipmentName.isEmpty() || partName.isEmpty()) {
        qWarning() << "[新增零件] 车型、设备、零件名称不能为空！";
        return false;
    }

    QSqlDatabase db = QSqlDatabase::database(m_dbInstance->getConnName());
    QSqlQuery query(db);

    // 2. 关键步骤：根据 车型名 + 设备名 查询对应的 equipment_id
    // 因为零件表需要 equipment_id 作为外键
    QString getEquipIdSql = R"(
                            SELECT fe.equipment_id
                            FROM fault_equipment fe
                            INNER JOIN vehicle v ON fe.vehicle_id = v.vehicle_id
                            WHERE v.vehicle_name = ? AND fe.equipment_name = ?
                            )";
    query.prepare(getEquipIdSql);
    query.bindValue(0, vehicleName);
    query.bindValue(1, equipmentName);

    if (!query.exec() || !query.next()) {
        qCritical() << "[新增零件] 未找到该设备对应的ID，可能是车型或设备名错误。";
        return false;
    }

    QString equipmentId = query.value("equipment_id").toString();

    // 3. 校验：该设备下是否已存在同名零件（可选，防止重复）
    QString checkSql = "SELECT part_name FROM fault_equipment_part WHERE equipment_id = ? AND part_name = ?";
    query.prepare(checkSql);
    query.bindValue(0, equipmentId);
    query.bindValue(1, partName);
    if (query.exec() && query.next()) {
        qWarning() << "[新增零件] 该设备下已存在同名零件：" << partName;
        return false;
    }

    // 4. 执行插入
    QString insertSql = R"(
                        INSERT INTO fault_equipment_part
                        (part_id, part_name, equipment_id, fault_reason, repair_suggest, fault_probability)
                        VALUES (?, ?, ?, ?, ?, ?)
                        )";

    query.prepare(insertSql);
    query.bindValue(0, generateUuid());       // 生成32位ID
    query.bindValue(1, partName);             // 零件名称
    query.bindValue(2, equipmentId);          // 关键：上面查到的外键ID
    query.bindValue(3, faultReason);          // 故障原因
    query.bindValue(4, repairSuggest);        // 维修建议
    query.bindValue(5, faultProbability);     // 故障概率

    if (query.exec()) {
        qInfo() << "[新增零件] 成功：" << partName;
        return true;
    } else {
        qCritical() << "[新增零件] 失败：" << query.lastError().text();
        return false;
    }
}

void ChangeFaultTable::initFaultTable()
{
    const QStringList headers = {
        "序号", "名称", "故障现象", "故障原因",
        "维修", "可能性", "权重"
    };
    QTableWidget* table = ui->tableWidget;

    // 基础配置
    table->setColumnCount(headers.size() + 1);
    table->setHorizontalHeaderLabels(headers);
    table->setColumnHidden(7, true); // 隐藏ID列

    // 性能优化：关闭冗余特性
    //    table->setAnimated(false);
    table->setMouseTracking(false);
    table->horizontalHeader()->setHighlightSections(false);

    // 交互配置
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setAlternatingRowColors(true);
    table->verticalHeader()->setVisible(false);
    table->verticalHeader()->setDefaultSectionSize(36);

    // 初始化自定义委托（核心优化：替代cellWidget）
    m_possibilityDelegate = new PossibilityDelegate(this);
    table->setItemDelegateForColumn(5, m_possibilityDelegate);

    // 表头尺寸配置：仅首次初始化，避免频繁计算
    table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
       // 第一列宽度设置为50px（可根据需求调整）
       table->setColumnWidth(0, 50);
       // 其他列设置为拉伸模式
       for (int i = 1; i < headers.size(); ++i) {
           table->horizontalHeader()->setSectionResizeMode(i, QHeaderView::Stretch);
       }
}

bool ChangeFaultTable::initDatabase()
{
    // 获取数据库操作单例对象
    m_dbInstance  = DBuse::getInstance();
    if (nullptr == m_dbInstance)
    {
        qCritical() << "数据库单例对象获取失败，程序退出！";
        return false;
    }

    // 1. 尝试建立数据库连接
    const bool connOk = m_dbInstance->openConnection();
    if (!connOk)
    {
        qCritical() << "数据库连接失败！";
        return false;
    }
    qInfo() << "数据库连接成功！";

    // 2. 判断当前数据库是否为空库(无数据表)，并打印所有表名
    const bool isDbEmpty = m_dbInstance->isDatabaseEmpty();
    if (isDbEmpty)
    {
        qInfo() << "当前数据库是空库，无任何数据表，开始执行建表操作...";
        // 空库时才执行建表，非空库跳过建表，避免重复建表报错
        const bool createOk = m_dbInstance->createAllTables();
        if (createOk)
        {
            qInfo() << "所有数据表创建成功！";
            m_dbInstance->insertTestData();

        }
        else
        {
            qCritical() << "数据表创建失败！";
        }
    }
    else
    {
        qInfo() << "当前数据库已存在数据表，表信息如上 ↑，无需重复建表";
    }
    return true;
}

void ChangeFaultTable::initComboBoxData()
{
    // 先清空下拉框，避免重复加载数据
    ui->cboVehicle->clear();
    ui->cboEquipment->clear();
    // 添加默认提示项（索引0为提示，绑定空数据，关键修复！）
    ui->cboVehicle->addItem("请选择车型", QVariant(""));
    ui->cboEquipment->addItem("请选择设备", QVariant(""));
    ui->cboEquipment->setEnabled(false);    //先选中车型

    // 只加载车型数据，设备数据由车型选中后联动加载
    bool vehicleLoadOk = loadVehicleData();
    if (vehicleLoadOk)
    {
        qInfo() << "下拉框-车型数据加载成功！";
    }
    else
    {
        qWarning() << "下拉框-车型数据加载失败！";
    }
}

bool ChangeFaultTable::loadVehicleData()
{
    // 前置校验
    if (!m_dbInstance || !m_dbInstance->openConnection()) {
        qCritical() << "[车型加载] 数据库未连接！";
        return false;
    }

    // 获取数据库连接（避免重复创建）
    QSqlDatabase db = QSqlDatabase::database(m_dbInstance->getConnName());
    QSqlQuery query(db);

    // 执行查询
    const QString sql = "SELECT DISTINCT vehicle_name FROM vehicle ORDER BY vehicle_name;";
    if (!query.exec(sql)) {
        qCritical() << "[车型加载] 查询失败：" << query.lastError().text();
        return false;
    }

    // 遍历结果（过滤空值）
    int loadCount = 0;
    while (query.next()) {
        const QString vehicleName = query.value("vehicle_name").toString().trimmed(); // 去除首尾空格
        if (!vehicleName.isEmpty()) {
            ui->cboVehicle->addItem(vehicleName, QVariant(vehicleName)); // 文本+用户数据（便于取值）
            loadCount++;
        }
    }

    // 空数据检测
    if (loadCount == 0) {
        qWarning() << "[车型加载] 车型表无有效数据！";
        return false;
    }

    qInfo() << "[车型加载] 成功加载" << loadCount << "条车型数据";
    return true;
}

void ChangeFaultTable::initSignalSlots()
{
    // 车型选中变化 → 联动刷新设备下拉框
    connect(ui->cboVehicle, static_cast<void (QComboBox::*)(int)>(&QComboBox::currentIndexChanged),
            this, &ChangeFaultTable::onVehicleChanged);
    // 设备选中变化 + 搜索框变化 → 执行筛选
    connect(ui->cboEquipment, &QComboBox::currentTextChanged, this, &ChangeFaultTable::onComboBoxChanged);
    connect(ui->lineEdit, &QLineEdit::textChanged,this,&ChangeFaultTable::onComboBoxChanged);
}

void ChangeFaultTable::onVehicleChanged(int index)
{
    // 索引0 = 请选择车型 → 清空设备框+禁用+重置筛选
    if(index == 0)
    {
        ui->cboEquipment->clear();
        ui->cboEquipment->addItem("请选择设备", QVariant(""));
        ui->cboEquipment->setEnabled(false);
        ui->lineEdit->clear();
        filterFaultData("", "", ""); // 加载全部数据
        return;
    }

    // 选中有效车型 → 加载该车型下的设备
    QString vehicleName = ui->cboVehicle->currentData().toString().trimmed();
    loadEquipmentDataByVehicle(vehicleName);

    // 联动筛选：选中车型后，自动筛选该车型的所有数据
    filterFaultData(vehicleName, "", "");
}

void ChangeFaultTable::filterFaultData(const QString &vehicle, const QString &equipment, const QString &searchKeyword)
{
    // 前置校验：数据库连接有效性校验
    if (!m_dbInstance || !m_dbInstance->openConnection()) {
        qCritical() << "[故障筛选] 数据库未连接！";
        return;
    }

    // 获取数据库连接 & 初始化查询对象
    QSqlDatabase db = QSqlDatabase::database(m_dbInstance->getConnName());
    QSqlQuery query(db);
    QList<QVariant> params;

    QString sql = R"(
                  SELECT
                  fep.part_id,
                  fep.part_name,
                  fe.fault_phenomenon,
                  fep.fault_reason,
                  fep.repair_suggest,
                  fep.fault_probability
                  FROM vehicle v
                  INNER JOIN fault_equipment fe ON v.vehicle_id = fe.vehicle_id
                  INNER JOIN fault_equipment_part fep ON fe.equipment_id = fep.equipment_id
                  WHERE 1=1
                  )";

    // 1. 拼接【车辆名称】精确筛选条件
    if (!vehicle.isEmpty()) {
        sql += " AND v.vehicle_name = ?";
        params.append(vehicle);
    }

    // 2. 拼接【故障设备名称】精确筛选条件
    if (!equipment.isEmpty()) {
        sql += " AND fe.equipment_name = ?";
        params.append(equipment);
    }

    if (!searchKeyword.isEmpty()) {
        // 步骤1：输入字符串拆分为单个字符（去重、过滤空字符）
        QStringList charList; // 存储去重后的单个字符
        QString trimmedKeyword = searchKeyword.trimmed();
        for (int i = 0; i < trimmedKeyword.length(); ++i) {
            QString singleChar = trimmedKeyword.mid(i, 1).trimmed();
            if (!singleChar.isEmpty() && !charList.contains(singleChar)) {
                charList.append(singleChar);
            }
        }

        if (!charList.isEmpty()) {
            // 步骤2：构建「单字符+OR关系」的匹配条件（任意字符匹配即命中）
            sql += " AND (";
            for (int i = 0; i < charList.size(); ++i) {
                if (i > 0) {
                    sql += " OR ";
                }
                // 单个字符匹配4个字段（OR关系），兼容空值
                sql += "( ";
                sql += "IFNULL(fe.fault_phenomenon, '') LIKE ? OR ";  // 优先级1
                sql += "IFNULL(fep.part_name, '') LIKE ? OR ";         // 优先级2
                sql += "IFNULL(fep.fault_reason, '') LIKE ? OR ";      // 优先级3
                sql += "IFNULL(fep.repair_suggest, '') LIKE ? ";       // 优先级4
                sql += ")";

                // 绑定当前字符的4个字段匹配参数（%字符%）
                QString likePattern = QString("%%1%").arg(charList.at(i));
                params.append(likePattern); // fault_phenomenon
                params.append(likePattern); // part_name
                params.append(likePattern); // fault_reason
                params.append(likePattern); // repair_suggest
            }
            sql += ")";

            // 步骤3：修复优先级排序（累加每个字符的匹配分数，避免语法错误）
            sql += " ORDER BY ";
            // 优先级打分规则：每个字符匹配高优先级字段则累加分数，总分越高排越前
            sql += "(";
            // 1. fault_phenomenon匹配分数（每个字符匹配得4分）
            sql += "CASE WHEN IFNULL(fe.fault_phenomenon, '') LIKE ? THEN 4 ELSE 0 END + ";
            for (int i = 1; i < charList.size(); ++i) {
                sql += "CASE WHEN IFNULL(fe.fault_phenomenon, '') LIKE ? THEN 4 ELSE 0 END + ";
            }
            // 2. part_name匹配分数（每个字符匹配得3分）
            sql += "CASE WHEN IFNULL(fep.part_name, '') LIKE ? THEN 3 ELSE 0 END + ";
            for (int i = 1; i < charList.size(); ++i) {
                sql += "CASE WHEN IFNULL(fep.part_name, '') LIKE ? THEN 3 ELSE 0 END + ";
            }
            // 3. fault_reason匹配分数（每个字符匹配得2分）
            sql += "CASE WHEN IFNULL(fep.fault_reason, '') LIKE ? THEN 2 ELSE 0 END + ";
            for (int i = 1; i < charList.size(); ++i) {
                sql += "CASE WHEN IFNULL(fep.fault_reason, '') LIKE ? THEN 2 ELSE 0 END + ";
            }
            // 4. repair_suggest匹配分数（每个字符匹配得1分）
            sql += "CASE WHEN IFNULL(fep.repair_suggest, '') LIKE ? THEN 1 ELSE 0 END";
            for (int i = 1; i < charList.size(); ++i) {
                sql += " + CASE WHEN IFNULL(fep.repair_suggest, '') LIKE ? THEN 1 ELSE 0 END";
            }
            sql += ") DESC, "; // 总分降序（优先级高的排前）
            // 保留故障概率排序（总分相同时生效）
            sql += "fep.fault_probability DESC ";

            // 步骤4：绑定排序的参数（每个字符的%字符%，按顺序绑定）
            // 先绑定fault_phenomenon的所有字符参数
            foreach (const QString& c, charList) {
                params.append(QString("%%1%").arg(c));
            }
            // 再绑定part_name的所有字符参数
            foreach (const QString& c, charList) {
                params.append(QString("%%1%").arg(c));
            }
            // 再绑定fault_reason的所有字符参数
            foreach (const QString& c, charList) {
                params.append(QString("%%1%").arg(c));
            }
            // 最后绑定repair_suggest的所有字符参数
            foreach (const QString& c, charList) {
                params.append(QString("%%1%").arg(c));
            }
        } else {
            // 输入全是空格/空字符，按故障概率排序
            sql += " ORDER BY fep.fault_probability DESC ";
        }
    } else {
        // 无搜索关键词，按故障概率排序
        sql += " ORDER BY fep.fault_probability DESC ";
    }

    // 绑定所有参数并执行查询
    query.prepare(sql);
    for (int i = 0; i < params.size(); ++i) {
        query.bindValue(i, params.at(i));
    }

    // 执行查询并捕获错误
    if (!query.exec()) {
        qCritical() << "[故障筛选] 查询失败：" << query.lastError().text();
        qCritical() << "[执行SQL] " << sql;
        qCritical() << "[绑定参数] " << params; // 调试用：输出绑定的参数
        return;
    }

    // 渲染表格数据
    renderFaultTable(query);
}

bool ChangeFaultTable::loadEquipmentDataByVehicle(const QString &vehicleName)
{
    // 前置校验
    if (!m_dbInstance || !m_dbInstance->openConnection()) {
        qCritical() << "[联动加载设备] 数据库未连接！";
        return false;
    }
    QString vehicleNameTrim = vehicleName.trimmed();
    if (vehicleNameTrim.isEmpty()) {
        qWarning() << "[联动加载设备] 车型名称为空！";
        return false;
    }

    // 清空设备下拉框原有数据，只保留默认项【请选择设备】
    ui->cboEquipment->clear();
    ui->cboEquipment->addItem("请选择设备", QVariant(""));
    ui->cboEquipment->setEnabled(true); // 启用设备下拉框

    // 获取数据库连接+执行查询：【只查当前选中车型】关联的故障设备，精准匹配
    QSqlDatabase db = QSqlDatabase::database(m_dbInstance->getConnName());
    QSqlQuery query(db);
    // 关联查询：通过vehicle_name找到vehicle_id，再查询该ID下的所有设备
    const QString sql = R"(
                        SELECT DISTINCT fe.equipment_name
                        FROM fault_equipment fe
                        INNER JOIN vehicle v ON fe.vehicle_id = v.vehicle_id
                        WHERE v.vehicle_name = ?
                        ORDER BY fe.equipment_name
                        )";

    query.prepare(sql);
    query.bindValue(0, vehicleNameTrim);
    if (!query.exec()) {
        qCritical() << "[联动加载设备] 查询失败：" << query.lastError().text();
        return false;
    }

    // 遍历结果加载设备数据
    int loadCount = 0;
    while (query.next()) {
        const QString equipName = query.value("equipment_name").toString().trimmed();
        if (!equipName.isEmpty()) {
            ui->cboEquipment->addItem(equipName, QVariant(equipName));
            loadCount++;
        }
    }

    // 空数据检测：当前车型无关联设备
    if (loadCount == 0) {
        qWarning() << "[联动加载设备] 车型【" << vehicleNameTrim << "】暂无关联故障设备！";
        return false;
    }

    qInfo() << "[联动加载设备] 车型【" << vehicleNameTrim << "】成功加载" << loadCount << "条设备数据";
    return true;
}

void ChangeFaultTable::renderFaultTable(QSqlQuery &query)
{
    QTableWidget* table = ui->tableWidget;
    const int COL_POSSIBILITY = 5;
    const int COL_WEIGHT = 6;
    const int COL_PART_ID =7;

    // 冻结视图，批量更新，减少重绘
    table->setUpdatesEnabled(false);
    table->clearContents();
    table->setRowCount(0);

    int row = 0;
    // 预查询是否有数据，提前判断
    if(!query.first()){
        qInfo() << "未查询到匹配的故障数据";
        table->setUpdatesEnabled(true);
        return;
    }
    // 回到查询起始位置
    query.seek(-1);

    while (query.next()) {
        table->insertRow(row);
        QString partId = query.value("part_id").toString().trimmed();

        // 设置单元格数据
        table->setItem(row, 0, new QTableWidgetItem(QString::number(row + 1)));
        table->setItem(row, 1, new QTableWidgetItem(query.value("part_name").toString().trimmed()));
        table->setItem(row, 2, new QTableWidgetItem(query.value("fault_phenomenon").toString().trimmed()));
        table->setItem(row, 3, new QTableWidgetItem(query.value("fault_reason").toString().trimmed()));
        table->setItem(row, 4, new QTableWidgetItem(query.value("repair_suggest").toString().trimmed()));

        // 概率列：仅设置数据，委托自动渲染
        bool convertOk = false;
        int possibilityValue = query.value("fault_probability").toInt(&convertOk);
        int displayVal = convertOk && possibilityValue >=0 && possibilityValue <=100 ? possibilityValue : -1;
        table->setItem(row, COL_POSSIBILITY, new QTableWidgetItem(QString::number(displayVal)));

        // 权重列与隐藏ID列
        table->setItem(row, COL_WEIGHT, new QTableWidgetItem("暂无数据"));
        table->setItem(row, COL_PART_ID, new QTableWidgetItem(partId));

        // 统一设置文本居中
        for (int col = 0; col < table->columnCount(); ++col) {
            QTableWidgetItem *item = table->item(row, col);
            if(item){
                item->setTextAlignment(Qt::AlignCenter);
            }
        }
        row++;
    }

    for (int i = 1; i < table->columnCount() - 1; ++i) { // -1 跳过隐藏的ID列
           table->horizontalHeader()->setSectionResizeMode(i, QHeaderView::Stretch);
       }
       // 2. 强制恢复第一列的固定模式和宽度（核心：防止被全局Stretch覆盖）
       table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
       table->setColumnWidth(0, 50); // 可根据需要调整为更小的值，如40、30

       // 恢复视图更新
       table->setUpdatesEnabled(true);

}

void ChangeFaultTable::onComboBoxChanged()
{
    // 关键：先判断下拉框索引，索引0是默认提示项，直接传空值
    QString vehicle = "";
    if(ui->cboVehicle->currentIndex() > 0)
    {
        vehicle = ui->cboVehicle->currentData().toString().trimmed();
    }

    QString equipment = "";
    if(ui->cboEquipment->currentIndex() > 0)
    {
        equipment = ui->cboEquipment->currentData().toString().trimmed();
    }

    const QString searchKeyword = ui->lineEdit->text().trimmed();
    filterFaultData(vehicle, equipment, searchKeyword);
}

bool ChangeFaultTable::addVehicle(const QString &vehicleName)
{
    // 1. 前置校验：数据库连接+非空判断
    if (!m_dbInstance || !m_dbInstance->openConnection()) {
        qCritical() << "[新增车型] 数据库未连接！";
        return false;
    }
    QString vehicleNameTrim = vehicleName.trimmed();
    if (vehicleNameTrim.isEmpty()) {
        qWarning() << "[新增车型] 车型名称不能为空！";
        return false;
    }

    // 2. 校验：该车型是否已存在（避免重复插入）
    QSqlDatabase db = QSqlDatabase::database(m_dbInstance->getConnName());
    QSqlQuery query(db);
    QString checkSql = "SELECT vehicle_name FROM vehicle WHERE vehicle_name = ?";
    query.prepare(checkSql);
    query.bindValue(0, vehicleNameTrim);
    if(query.exec() && query.next()){
        qWarning() << "[新增车型] 车型【" << vehicleNameTrim << "】已存在，无需重复添加！";
        return false;
    }

    // 3. 执行插入：生成32位ID + 参数化插入 防止SQL注入
    QString sql = "INSERT INTO vehicle (vehicle_id, vehicle_name) VALUES (?, ?)";
    query.prepare(sql);
    query.bindValue(0, generateUuid()); // 生成唯一主键ID
    query.bindValue(1, vehicleNameTrim);

    if (query.exec()) {
        qInfo() << "[新增车型] 车型【" << vehicleNameTrim << "】新增成功！";
        return true;
    } else {
        qCritical() << "[新增车型] 插入失败：" << query.lastError().text();
        return false;
    }
}

QString ChangeFaultTable::generateUuid()
{
    QUuid uuid = QUuid::createUuid();
    QString uuidStr = uuid.toString().remove("{").remove("}").remove("-");
    return uuidStr.left(32); // 确保是32位，完全匹配建表的VARCHAR(32)
}

bool ChangeFaultTable::addEquipment(const QString &vehicleName, const QString &equipmentName, const QString &faultPhenomenon)
{
    // 1. 前置校验
    if (!m_dbInstance || !m_dbInstance->openConnection()) {
        qCritical() << "[新增设备] 数据库未连接！";
        return false;
    }
    QString equipNameTrim = equipmentName.trimmed();
    QString faultPheTrim = faultPhenomenon.trimmed();
    QString vehicleNameTrim = vehicleName.trimmed();
    if (equipNameTrim.isEmpty()) {
        qWarning() << "[新增设备] 设备名称不能为空！";
        return false;
    }
    if (faultPheTrim.isEmpty()) {
        qWarning() << "[新增设备] 故障现象不能为空！";
        return false;
    }
    if (vehicleNameTrim.isEmpty()) {
        qWarning() << "[新增设备] 请先选择归属车型！";
        return false;
    }

    // 2. 先查询：获取该车型对应的vehicle_id（外键关联核心）
    QSqlDatabase db = QSqlDatabase::database(m_dbInstance->getConnName());
    QSqlQuery query(db);
    QString getVehicleIdSql = "SELECT vehicle_id FROM vehicle WHERE vehicle_name = ?";
    query.prepare(getVehicleIdSql);
    query.bindValue(0,vehicleNameTrim);
    QString vehicleId;
    if(!query.exec() || !query.next()){
        qCritical() << "[新增设备] 车型【" << vehicleNameTrim << "】不存在，请先新增车型！";
        return false;
    } else {
        vehicleId = query.value("vehicle_id").toString();
    }

    // 3. 校验：该车型下是否已存在该设备（避免重复）
    QString checkSql = "SELECT equipment_name FROM fault_equipment WHERE vehicle_id = ? AND equipment_name = ?";
    query.prepare(checkSql);
    query.bindValue(0, vehicleId);
    query.bindValue(1, equipNameTrim);
    if(query.exec() && query.next()){
        qWarning() << "[新增设备] 车型【" << vehicleNameTrim << "】下的设备【" << equipNameTrim << "】已存在！";
        return false;
    }

    // 4. 执行插入：生成32位设备ID + 参数化插入
    QString sql = "INSERT INTO fault_equipment (equipment_id, equipment_name, vehicle_id, fault_phenomenon) VALUES (?, ?, ?, ?)";
    query.prepare(sql);
    query.bindValue(0, generateUuid()); // 生成唯一设备主键ID
    query.bindValue(1, equipNameTrim);
    query.bindValue(2, vehicleId);
    query.bindValue(3, faultPheTrim);

    if (query.exec()) {
        qInfo() << "[新增设备] 设备【" << equipNameTrim << "】新增成功，归属车型：" << vehicleNameTrim;
        return true;
    } else {
        qCritical() << "[新增设备] 插入失败：" << query.lastError().text();
        return false;
    }
}



void ChangeFaultTable::on_pushButton_3_clicked()
{
    flag2 = !flag2;
    if(flag2){
        ui->pushButton_3->setText("隐藏新增车型设备");
        ui->groupBox_6->show();
    }
    else {
        ui->pushButton_3->setText("展开新增车型设备");
        ui->groupBox_6->hide();
    }
}

void ChangeFaultTable::on_pushButton_4_clicked()
{
    flag3 = !flag3;
    if(flag3){
        ui->pushButton_4->setText("隐藏新增故障");
        ui->groupBox_7->show();
    }
    else {
        ui->pushButton_4->setText("展开新增故障");
        ui->groupBox_7->hide();
    }
}
