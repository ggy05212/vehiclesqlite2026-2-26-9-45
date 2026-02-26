#include "showfaulttable.h"
#include "ui_ShowFaultTable.h"
#include "dbuse.h"
#include <QTimer>
#include <QEvent>
#include <QGroupBox>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QDebug>


/**
 * @brief ShowFaultTable类构造函数
 * @param parent 父窗口指针
 * @details 初始化UI界面，完成数据库连接、下拉框数据加载、信号槽绑定等初始化工作
 */
ShowFaultTable::ShowFaultTable(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ShowFaultTable)
{
    ui->setupUi(this);
    initFaulTable();
    if(initDatabase()){
        initComboBoxData();
        initSignalSlots();
        filterFaultData("", "","");
    }
}


/**
 * @brief ShowFaultTable类析构函数
 * @details 释放UI资源
 */
ShowFaultTable::~ShowFaultTable()
{
    delete ui;
}


/**
 * @brief 初始化数据库连接
 * @return 数据库初始化成功返回true，失败返回false
 * @details 1. 获取数据库单例对象 2. 建立数据库连接 3. 检查数据库是否为空，空则创建表并插入测试数据
 */
bool ShowFaultTable::initDatabase()
{
    m_dbInstance  = DBuse::getInstance();
    if (nullptr == m_dbInstance)
    {
        qCritical() << "数据库单例对象获取失败，程序退出！";
        return false;
    }

    const bool connOk = m_dbInstance->openConnection();
    if (!connOk)
    {
        qCritical() << "数据库连接失败！";
        return false;
    }
    qInfo() << "数据库连接成功！";

    const bool isDbEmpty = m_dbInstance->isDatabaseEmpty();
    if (isDbEmpty)
    {
        qInfo() << "当前数据库是空库，无任何数据表，开始执行建表操作...";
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
        qInfo() << "当前数据库已存在数据表，无需重复建表";
    }
    return true;
}


/**
 * @brief 初始化故障数据表控件
 * @details 1. 设置表格列头、列数 2. 配置表格基础属性（交互、样式、性能）3. 设置自定义委托 4. 配置表头尺寸
 */
void ShowFaultTable::initFaulTable()
{
    const QStringList headers = {
        "序号", "名称", "故障现象", "故障原因",
        "维修", "可能性", "权重"
    };
    QTableWidget* table = ui->tableWidget_2;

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


/**
 * @brief 初始化下拉框数据
 * @details 1. 清空下拉框 2. 添加默认选项 3. 禁用设备下拉框 4. 加载车型数据
 */
void ShowFaultTable::initComboBoxData()
{
    ui->cboVehicle_2->clear();
    ui->cboEquipment_2->clear();

    ui->cboVehicle_2->addItem("请选择车型", QVariant(""));
    ui->cboEquipment_2->addItem("请选择设备", QVariant(""));
    ui->cboEquipment_2->setEnabled(false);

    bool vehicleLoadOk = loadVehicleData();
    if (vehicleLoadOk) {
        qInfo() << "下拉框-车型数据加载成功！";
    } else {
        qWarning() << "下拉框-车型数据加载失败！";
    }
}


/**
 * @brief 加载车型数据到车型下拉框
 * @return 加载成功返回true，失败返回false
 * @details 从数据库查询所有车型名称，去重后添加到车型下拉框
 */
bool ShowFaultTable::loadVehicleData()
{
    if (!m_dbInstance || !m_dbInstance->openConnection()) {
        qCritical() << "[车型加载] 数据库未连接！";
        return false;
    }

    QSqlDatabase db = QSqlDatabase::database(m_dbInstance->getConnName());
    QSqlQuery query(db);
    const QString sql = "SELECT DISTINCT vehicle_name FROM vehicle ORDER BY vehicle_name;";

    if (!query.exec(sql)) {
        qCritical() << "[车型加载] 查询失败：" << query.lastError().text();
        return false;
    }

    int loadCount = 0;
    while (query.next()) {
        const QString vehicleName = query.value("vehicle_name").toString().trimmed();
        if (!vehicleName.isEmpty()) {
            ui->cboVehicle_2->addItem(vehicleName, vehicleName);
            loadCount++;
        }
    }

    if (loadCount == 0) {
        qWarning() << "[车型加载] 车型表无有效数据！";
        return false;
    }

    qInfo() << "[车型加载] 成功加载" << loadCount << "条车型数据";
    return true;
}


/**
 * @brief 初始化信号槽绑定
 * @details 绑定车型下拉框、设备下拉框、搜索框的变化信号到对应的槽函数
 */
void ShowFaultTable::initSignalSlots()
{
    connect(ui->cboVehicle_2, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &ShowFaultTable::onVehicleChanged);
    connect(ui->cboEquipment_2, &QComboBox::currentTextChanged, this, &ShowFaultTable::onComboBoxChanged);
    connect(ui->lineEdit_2, &QLineEdit::textChanged, this, &ShowFaultTable::onComboBoxChanged);
}


/**
 * @brief 车型下拉框变化槽函数
 * @param index 当前选中的索引
 * @details 1. 索引为0（默认选项）时清空设备下拉框并禁用 2. 否则加载对应车型的设备数据并执行筛选查询
 */
void ShowFaultTable::onVehicleChanged(int index)
{
    if(index == 0)
    {
        ui->cboEquipment_2->clear();
        ui->cboEquipment_2->addItem("请选择设备", QVariant(""));
        ui->cboEquipment_2->setEnabled(false);
        ui->lineEdit_2->clear();
        filterFaultData("", "", "");
        return;
    }

    QString vehicleName = ui->cboVehicle_2->currentData().toString().trimmed();
    loadEquipmentDataByVehicle(vehicleName);
    filterFaultData(vehicleName, "", "");
}


/**
 * @brief 筛选故障数据并刷新表格
 * @param vehicle 车型名称（为空则不筛选）
 * @param equipment 设备名称（为空则不筛选）
 * @param searchKeyword 搜索关键词（为空则不筛选）
 * @details 1. 构建动态SQL查询语句 2. 绑定查询参数 3. 执行查询 4. 渲染表格数据
 */
void ShowFaultTable::filterFaultData(const QString &vehicle, const QString &equipment, const QString &searchKeyword)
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

    // 终极优化版：单字符拆分 + 字段优先级匹配（fault_phenomenon>part_name>fault_reason>repair_suggest）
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


/**
 * @brief 根据车型加载对应的设备数据到设备下拉框
 * @param vehicleName 车型名称
 * @return 加载成功返回true，失败返回false
 * @details 从数据库查询指定车型关联的设备名称，去重后添加到设备下拉框
 */
bool ShowFaultTable::loadEquipmentDataByVehicle(const QString &vehicleName)
{
    if (!m_dbInstance || !m_dbInstance->openConnection() || vehicleName.trimmed().isEmpty()) {
        qCritical() << "[联动加载设备] 参数或数据库异常！";
        return false;
    }

    ui->cboEquipment_2->clear();
    ui->cboEquipment_2->addItem("请选择设备", QVariant(""));
    ui->cboEquipment_2->setEnabled(true);

    QSqlDatabase db = QSqlDatabase::database(m_dbInstance->getConnName());
    QSqlQuery query(db);
    const QString sql = R"(
        SELECT DISTINCT fe.equipment_name
        FROM fault_equipment fe
        INNER JOIN vehicle v ON fe.vehicle_id = v.vehicle_id
        WHERE v.vehicle_name = ?
        ORDER BY fe.equipment_name
    )";

    query.prepare(sql);
    query.bindValue(0, vehicleName.trimmed());

    if (!query.exec()) {
        qCritical() << "[联动加载设备] 查询失败：" << query.lastError().text();
        return false;
    }

    int loadCount = 0;
    while (query.next()) {
        const QString equipName = query.value("equipment_name").toString().trimmed();
        if (!equipName.isEmpty()) {
            ui->cboEquipment_2->addItem(equipName, equipName);
            loadCount++;
        }
    }

    if (loadCount == 0) {
        qWarning() << "[联动加载设备] 车型【" << vehicleName << "】暂无关联故障设备！";
        return false;
    }

    qInfo() << "[联动加载设备] 车型【" << vehicleName << "】成功加载" << loadCount << "条设备数据";
    return true;
}


/**
 * @brief 将查询结果渲染到故障数据表中
 * @param query 已执行的SQL查询对象
 * @details 1. 冻结表格更新（提升性能）2. 清空表格 3. 遍历查询结果填充表格 4. 恢复表格更新
 */
void ShowFaultTable::renderFaultTable(QSqlQuery &query)
{
    QTableWidget* table = ui->tableWidget_2;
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


/**
 * @brief 下拉框/搜索框变化槽函数
 * @details 获取当前选中的车型、设备和搜索关键词，执行故障数据筛选
 */
void ShowFaultTable::onComboBoxChanged()
{
    QString vehicle = ui->cboVehicle_2->currentIndex() > 0 ?
                      ui->cboVehicle_2->currentData().toString().trimmed() : "";

    QString equipment = ui->cboEquipment_2->currentIndex() > 0 ?
                        ui->cboEquipment_2->currentData().toString().trimmed() : "";

    const QString faultPhenomenon  = ui->lineEdit_2->text().trimmed();
    filterFaultData(vehicle, equipment, faultPhenomenon);
}
