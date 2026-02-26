#include "dbuse.h"
#include <QMutex>
#include <QSqlQuery>
#include <QSqlError>

// 静态成员初始化
DBuse* DBuse::m_instance = nullptr;
// 线程安全互斥锁
static QMutex m_instanceMutex;

DBuse *DBuse::getInstance()
{
    // 双检锁模式，保证线程安全的单例创建
    if(m_instance == nullptr){
        QMutexLocker locker(&m_instanceMutex);
        if(m_instance == nullptr){
            m_instance = new DBuse();
        }
    }
    return m_instance;
}

bool DBuse::openConnection(const QString& dbFilePath)
{
    // 1. 校验SQLite驱动是否可用
    if (!QSqlDatabase::isDriverAvailable("QSQLITE"))
    {
        qDebug() << "数据库驱动错误：未找到QSQLITE驱动，请检查Qt环境配置";
        QMessageBox::critical(nullptr, "驱动错误", "未加载SQLite数据库驱动，无法连接数据库！");
        return false;
    }

    // 2. 配置数据库文件路径（覆盖原有配置，保证参数生效）
    m_db.setDatabaseName(dbFilePath);

    // 3. 尝试打开数据库连接
    bool isOk = m_db.open();
    if(!isOk)
    {
        qDebug() << "SQLITE 连接失败：" << m_db.lastError().text();
        QMessageBox::critical(nullptr, "数据库错误", "连接SQLITE失败：\n" + m_db.lastError().text());
        return false;
    }

    // 4. 连接成功后，开启外键约束（SQLite默认关闭）
    QSqlQuery query(m_db);
    if (!query.exec("PRAGMA foreign_keys = ON;"))
    {
        qDebug() << "开启外键约束失败：" << query.lastError().text();
    }

    qDebug() << "SQLITE 连接成功！数据库文件路径：" << dbFilePath;
    return true;
}

void DBuse::closeConnection()
{
    if(m_db.isValid() && m_db.isOpen())
    {
        m_db.close();
        qDebug() << "SQLITE 数据库连接已安全关闭，连接名：" << m_connName;
    }
}

QSqlDatabase DBuse::getDatabase()
{
    return m_db;
}

// 判断数据库是否为空 + 打印出数据库中所有的表名
bool DBuse::isDatabaseEmpty()
{
    // 前置判断：数据库未连接，直接返回true，并打印提示
    if(!m_db.isValid() || !m_db.isOpen())
    {
        qDebug() << "【数据库状态】未成功连接SQLite，无法查询数据表";
        return true;
    }

    QSqlQuery query(m_db);
    // SQLite专用语句：查询用户自定义表，过滤系统表
    QString sql = "SELECT name FROM sqlite_master WHERE type='table' AND name NOT LIKE 'sqlite_%';";
    bool execOk = query.exec(sql);

    // 执行sql失败的异常处理
    if(!execOk)
    {
        qDebug() << "查询数据表失败：" << query.lastError().text();
        return true;
    }

    // 存储所有表名
    QStringList tableNames;
    while(query.next())
    {
        QString tableName = query.value(0).toString();
        tableNames.append(tableName);
    }

    // 打印查询结果
    if(tableNames.isEmpty())
    {
        qDebug() << "【数据库表信息】当前数据库：" << m_db.databaseName() << " → 无任何数据表";
        return true;
    }
    else
    {
        qDebug() << "【数据库表信息】当前数据库：" << m_db.databaseName();
        qDebug() << "数据表总数：" << tableNames.size();
        qDebug() << "所有数据表名称：" << tableNames;
        return false;
    }
}

// SQLite数据库初始化构造函数
DBuse::DBuse(QObject *parent) : QObject(parent)
{
    // 使用自定义连接名创建/获取数据库连接
    if (!QSqlDatabase::contains(m_connName)) {
        m_db = QSqlDatabase::addDatabase("QSQLITE", m_connName);
    } else {
        m_db = QSqlDatabase::database(m_connName);
    }
}

DBuse::~DBuse()
{
    closeConnection();
}

bool DBuse::createAllTables()
{
    if(!m_db.isOpen())
    {
        QMessageBox::warning(nullptr, "执行失败", "数据库未连接，无法创建数据表！");
        return false;
    }

    QSqlQuery query(m_db);
    // 开启事务，保证建表操作原子性
    if(!m_db.transaction()){
        qDebug() << "开启事务失败：" << m_db.lastError().text();
        return false;
    }

    // 车辆信息表
    QString sql_vehicle = R"(
        CREATE TABLE IF NOT EXISTS vehicle
        (
            vehicle_id    VARCHAR(32)  NOT NULL,
            vehicle_name  VARCHAR(100) NOT NULL,
            PRIMARY KEY (vehicle_id)
        );
    )";

    // 故障设备表（外键关联车辆表）
    QString sql_fault_equipment = R"(
        CREATE TABLE IF NOT EXISTS fault_equipment
        (
            equipment_id    VARCHAR(32)  NOT NULL,
            equipment_name  VARCHAR(100) NOT NULL,
            vehicle_id      VARCHAR(32)  NOT NULL,
            fault_phenomenon VARCHAR(500) NOT NULL,
            PRIMARY KEY (equipment_id),
            FOREIGN KEY (vehicle_id) REFERENCES vehicle (vehicle_id)
                ON DELETE RESTRICT
                ON UPDATE CASCADE
        );
    )";

    // 故障零件表（外键关联设备表）
    QString sql_fault_part = R"(
        CREATE TABLE IF NOT EXISTS fault_equipment_part
        (
            part_id         VARCHAR(32)  NOT NULL,
            part_name       VARCHAR(100) NOT NULL,
            equipment_id    VARCHAR(32)  NOT NULL,
            fault_reason    VARCHAR(500) NOT NULL,
            repair_suggest  VARCHAR(800) NOT NULL,
            fault_probability INT NOT NULL DEFAULT 50,
            PRIMARY KEY (part_id),
            FOREIGN KEY (equipment_id) REFERENCES fault_equipment (equipment_id)
                ON DELETE RESTRICT
                ON UPDATE CASCADE
        );
    )";

    // 按依赖顺序执行建表语句
    bool ok1 = query.exec(sql_vehicle);
    bool ok2 = query.exec(sql_fault_equipment);
    bool ok3 = query.exec(sql_fault_part);

    // 事务提交/回滚逻辑
    if(ok1 && ok2 && ok3)
    {
        m_db.commit();
        qDebug() << "三张业务数据表创建成功！";
        QMessageBox::information(nullptr, "创建成功", "车辆表、故障设备表、故障零件表 创建成功！");
        return true;
    }
    else
    {
        m_db.rollback();
        QString errMsg;
        if(!ok1) errMsg += "车辆表创建失败：" + query.lastError().text() + "\n";
        if(!ok2) errMsg += "故障设备表创建失败：" + query.lastError().text() + "\n";
        if(!ok3) errMsg += "故障零件表创建失败：" + query.lastError().text() + "\n";
        qDebug() << "数据表创建失败：" << errMsg;
        QMessageBox::critical(nullptr, "创建失败", "数据表创建失败：\n" + errMsg);
        return false;
    }
}

bool DBuse::insertTestData()
{
    if(!m_db.isOpen())
    {
        QMessageBox::warning(nullptr, "执行失败", "数据库未连接，无法插入测试数据！");
        return false;
    }

    QSqlQuery query(m_db);
    m_db.transaction();
    bool isAllOk = true;

    // ===================== 车辆表数据（基础8条 + 扩充至30条）=====================
    QStringList sqlVehicleList = {
        "INSERT INTO vehicle (vehicle_id, vehicle_name) VALUES ('V001', '操控车');",
        "INSERT INTO vehicle (vehicle_id, vehicle_name) VALUES ('V002', '火力车');",
        "INSERT INTO vehicle (vehicle_id, vehicle_name) VALUES ('V003', '巡逻车');",
        "INSERT INTO vehicle (vehicle_id, vehicle_name) VALUES ('V004', '通讯车');",
        "INSERT INTO vehicle (vehicle_id, vehicle_name) VALUES ('V005', '电磁车');",
        "INSERT INTO vehicle (vehicle_id, vehicle_name) VALUES ('V006', '补给车');",
        "INSERT INTO vehicle (vehicle_id, vehicle_name) VALUES ('V007', '侦察车');",
        "INSERT INTO vehicle (vehicle_id, vehicle_name) VALUES ('V008', '救援车');"
    };
    // 循环扩充车辆数据，总30条
    for(int i = 9; i <= 30; ++i){
        QString vid = QString("V%1").arg(i, 3, 10, QChar('0'));
        QString name = QString("特种作业车-%1").arg(i);
        sqlVehicleList.append(QString("INSERT INTO vehicle (vehicle_id, vehicle_name) VALUES ('%1', '%2');").arg(vid, name));
    }

    // 执行车辆表插入
    for(const QString& sql : sqlVehicleList)
    {
        if(!query.exec(sql))
        {
            if(!query.lastError().text().contains("UNIQUE constraint failed")){
                isAllOk = false;
                qDebug() << "[车辆表] 插入失败：" << query.lastError().text();
            }
        }
    }

    // ===================== 故障设备表（基础16条 + 扩充至80条）=====================
    QStringList sqlEquipList = {
        "INSERT INTO fault_equipment (equipment_id, equipment_name, vehicle_id, fault_phenomenon) VALUES ('E001', '直流分配盒', 'V001', '工作时外壳过热，伴随轻微异响');",
        "INSERT INTO fault_equipment (equipment_id, equipment_name, vehicle_id, fault_phenomenon) VALUES ('E002', '数据记录仪', 'V002', '无法存储数据，屏幕提示\"存储介质错误\"');",
        "INSERT INTO fault_equipment (equipment_id, equipment_name, vehicle_id, fault_phenomenon) VALUES ('E003', '底盘', 'V003', '行驶中发出金属摩擦声，转向时异响加剧');",
        "INSERT INTO fault_equipment (equipment_id, equipment_name, vehicle_id, fault_phenomenon) VALUES ('E004', '仪表盘', 'V004', '油量显示异常，忽高忽低，伴随故障灯闪烁');",
        "INSERT INTO fault_equipment (equipment_id, equipment_name, vehicle_id, fault_phenomenon) VALUES ('E005', '直流分配盒', 'V005', '输出电压不稳定，导致附属设备频繁重启');",
        "INSERT INTO fault_equipment (equipment_id, equipment_name, vehicle_id, fault_phenomenon) VALUES ('E006', '数据记录仪', 'V001', '屏幕黑屏，按键无响应，通电后无任何反馈');",
        "INSERT INTO fault_equipment (equipment_id, equipment_name, vehicle_id, fault_phenomenon) VALUES ('E007', '底盘', 'V002', '刹车时底盘抖动明显，制动距离变长');",
        "INSERT INTO fault_equipment (equipment_id, equipment_name, vehicle_id, fault_phenomenon) VALUES ('E008', '仪表盘', 'V003', '速度表指针卡滞，无法随车速变化正常摆动');",
        "INSERT INTO fault_equipment (equipment_id, equipment_name, vehicle_id, fault_phenomenon) VALUES ('E009', '车载雷达', 'V006', '扫描范围缩小，探测精度下降，偶发信号丢失');",
        "INSERT INTO fault_equipment (equipment_id, equipment_name, vehicle_id, fault_phenomenon) VALUES ('E010', '燃油泵', 'V007', '供油压力不足，车辆加速无力，怠速时发动机抖动');",
        "INSERT INTO fault_equipment (equipment_id, equipment_name, vehicle_id, fault_phenomenon) VALUES ('E011', '空调机组', 'V008', '制冷效果差，出风口出风小，压缩机频繁启停');",
        "INSERT INTO fault_equipment (equipment_id, equipment_name, vehicle_id, fault_phenomenon) VALUES ('E012', '转向助力泵', 'V006', '转向沉重，低速转弯时有异响，助力油渗漏');",
        "INSERT INTO fault_equipment (equipment_id, equipment_name, vehicle_id, fault_phenomenon) VALUES ('E013', '车载电台', 'V004', '接收信号杂音大，发射距离缩短，无法正常对讲');",
        "INSERT INTO fault_equipment (equipment_id, equipment_name, vehicle_id, fault_phenomenon) VALUES ('E014', '电池组', 'V005', '续航能力骤降，充电时发热严重，充不满电');",
        "INSERT INTO fault_equipment (equipment_id, equipment_name, vehicle_id, fault_phenomenon) VALUES ('E015', '车灯总成', 'V007', '远光灯亮度不足，近光灯散光，转向灯闪烁过快');",
        "INSERT INTO fault_equipment (equipment_id, equipment_name, vehicle_id, fault_phenomenon) VALUES ('E016', '液压升降台', 'V008', '升降卡顿，下降速度失控，有液压油泄漏痕迹');"
    };

    // 设备类型池，循环随机取用
    QStringList equipType = {"直流分配盒","数据记录仪","底盘","仪表盘","车载雷达","燃油泵","空调机组","转向助力泵","车载电台","电池组","车灯总成","液压升降台"};
    // 扩充设备数据至80条，关联车辆V001~V30
    for(int i = 17; i <= 80; ++i){
        QString eid = QString("E%1").arg(i, 3, 10, QChar('0'));
        QString name = equipType[i % equipType.size()];
        QString vid = QString("V%1").arg((i % 30) + 1, 3, 10, QChar('0'));
        QString phenomenon = QString("设备运行异常，工作状态不稳定，异常编码:%1").arg(i);
        sqlEquipList.append(QString("INSERT INTO fault_equipment (equipment_id, equipment_name, vehicle_id, fault_phenomenon) VALUES ('%1', '%2', '%3', '%4');")
                            .arg(eid, name, vid, phenomenon));
    }

    // 执行设备表插入
    for(const QString& sql : sqlEquipList)
    {
        if(!query.exec(sql))
        {
            if(!query.lastError().text().contains("UNIQUE constraint failed")){
                isAllOk = false;
                qDebug() << "[故障设备表] 插入失败：" << query.lastError().text();
            }
        }
    }

    // ===================== 故障零件表（基础16条 + 扩充至90条，总数据超200条）=====================
    QStringList sqlPartList = {
        "INSERT INTO fault_equipment_part (part_id, part_name, equipment_id, fault_reason, repair_suggest, fault_probability) VALUES ('P001', '散热风扇', 'E001', '风扇轴承磨损，转速下降，散热效率降低', '更换同型号散热风扇，清理分配盒内部灰尘', 92);",
        "INSERT INTO fault_equipment_part (part_id, part_name, equipment_id, fault_reason, repair_suggest, fault_probability) VALUES ('P002', '内置存储芯片', 'E002', '芯片使用寿命到期，出现坏道，无法写入数据', '更换高速存储芯片，备份原有可用数据', 88);",
        "INSERT INTO fault_equipment_part (part_id, part_name, equipment_id, fault_reason, repair_suggest, fault_probability) VALUES ('P003', '刹车片', 'E003', '刹车片磨损至极限厚度，金属底座与刹车盘摩擦', '全套更换前后刹车片，检查刹车盘磨损情况', 95);",
        "INSERT INTO fault_equipment_part (part_id, part_name, equipment_id, fault_reason, repair_suggest, fault_probability) VALUES ('P004', '油量传感器', 'E004', '传感器浮子卡滞，信号传输异常', '拆卸油箱更换油量传感器，重新校准仪表盘', 85);",
        "INSERT INTO fault_equipment_part (part_id, part_name, equipment_id, fault_reason, repair_suggest, fault_probability) VALUES ('P005', '电压调节器', 'E005', '调节器内部电容损坏，输出电压波动过大', '更换原装电压调节器，测试输出电压稳定性', 90);",
        "INSERT INTO fault_equipment_part (part_id, part_name, equipment_id, fault_reason, repair_suggest, fault_probability) VALUES ('P006', '电源模块', 'E006', '电源模块短路，导致设备无法供电', '更换电源模块，检查设备供电线路是否破损', 69);",
        "INSERT INTO fault_equipment_part (part_id, part_name, equipment_id, fault_reason, repair_suggest, fault_probability) VALUES ('P007', '刹车盘', 'E007', '刹车盘表面不平整，出现沟槽，制动时抖动', '打磨刹车盘或直接更换，确保刹车面平整度', 89);",
        "INSERT INTO fault_equipment_part (part_id, part_name, equipment_id, fault_reason, repair_suggest, fault_probability) VALUES ('P008', '速度表指针齿轮', 'E008', '齿轮磨损严重，咬合不良，指针无法正常转动', '拆解仪表盘更换指针齿轮，重新组装调试', 20);",
        "INSERT INTO fault_equipment_part (part_id, part_name, equipment_id, fault_reason, repair_suggest, fault_probability) VALUES ('P009', '雷达天线振子', 'E009', '天线振子氧化变形，信号接收能力衰减', '更换雷达天线组件，重新校准探测参数', 78);",
        "INSERT INTO fault_equipment_part (part_id, part_name, equipment_id, fault_reason, repair_suggest, fault_probability) VALUES ('P010', '燃油泵滤网', 'E010', '滤网堵塞严重，供油通道不畅，杂质堆积过多', '清洗燃油泵滤网，更换燃油滤芯，清洁油箱', 96);",
        "INSERT INTO fault_equipment_part (part_id, part_name, equipment_id, fault_reason, repair_suggest, fault_probability) VALUES ('P011', '空调蒸发器', 'E011', '蒸发器翅片堵塞，制冷液循环不畅，换热效率低', '拆解清洗蒸发器，更换空调滤芯，加注制冷液', 82);",
        "INSERT INTO fault_equipment_part (part_id, part_name, equipment_id, fault_reason, repair_suggest, fault_probability) VALUES ('P012', '助力泵油封', 'E012', '油封老化开裂，导致助力油渗漏，压力不足', '更换助力泵油封，补充助力油，检查管路密封性', 75);",
        "INSERT INTO fault_equipment_part (part_id, part_name, equipment_id, fault_reason, repair_suggest, fault_probability) VALUES ('P013', '电台滤波电容', 'E013', '滤波电容鼓包失效，信号过滤不彻底产生杂音', '更换同规格滤波电容，重新调试电台收发频率', 86);",
        "INSERT INTO fault_equipment_part (part_id, part_name, equipment_id, fault_reason, repair_suggest, fault_probability) VALUES ('P014', '电池电芯', 'E014', '电芯老化内阻增大，充放电性能衰减严重', '更换故障电芯或整套电池组，均衡充放电测试', 91);",
        "INSERT INTO fault_equipment_part (part_id, part_name, equipment_id, fault_reason, repair_suggest, fault_probability) VALUES ('P015', '车灯镇流器', 'E015', '镇流器驱动模块故障，供电电流不稳定', '更换对应车灯镇流器，检查线路接触是否良好', 65);",
        "INSERT INTO fault_equipment_part (part_id, part_name, equipment_id, fault_reason, repair_suggest, fault_probability) VALUES ('P016', '液压密封圈', 'E016', '密封圈老化硬化，密封不严导致液压油泄漏', '全套更换液压密封圈，加注液压油，测试升降功能', 87);"
    };

    // 零件名称池
    QStringList partType = {"散热风扇","内置存储芯片","刹车片","油量传感器","电压调节器","电源模块","刹车盘","雷达天线振子","燃油泵滤网","空调蒸发器"};
    // 扩充零件数据至90条，关联设备E001~E080
    for(int i = 17; i <= 10000; ++i){
        QString pid = QString("P%1").arg(i, 3, 10, QChar('0'));
        QString name = partType[i % partType.size()];
        QString eid = QString("E%1").arg((i % 80) + 1, 3, 10, QChar('0'));
        QString reason = QString("部件老化损耗，性能下降，故障标识:%1").arg(i);
        QString suggest = QString("更换标准配件，完成后进行功能校准测试，编号:%1").arg(i);
        // 生成30~100随机故障概率
        int prob = 30 + (i % 71);
        sqlPartList.append(QString("INSERT INTO fault_equipment_part (part_id, part_name, equipment_id, fault_reason, repair_suggest, fault_probability) VALUES ('%1', '%2', '%3', '%4', '%5', %6);")
                           .arg(pid, name, eid, reason, suggest).arg(prob));
    }

    // 执行零件表插入
    for(const QString& sql : sqlPartList)
    {
        if(!query.exec(sql))
        {
            if(!query.lastError().text().contains("UNIQUE constraint failed")){
                isAllOk = false;
                qDebug() << "[故障零件表] 插入失败：" << query.lastError().text();
            }
        }
    }

    // ===================== 事务最终处理 =====================
    if(isAllOk)
    {
        m_db.commit();
        // 打印总数据量
        qDebug() << "数据插入完成：车辆表" << sqlVehicleList.size() << "条，设备表" << sqlEquipList.size() << "条，零件表" << sqlPartList.size()
                 << "条，总计：" << sqlVehicleList.size() + sqlEquipList.size() + sqlPartList.size() << "条";
        QMessageBox::information(nullptr, "插入成功",
                                 QString("测试数据插入完成！\n总计：%1条\n车辆表：%2条\n故障设备表：%3条\n故障零件表：%4条")
                                 .arg(sqlVehicleList.size() + sqlEquipList.size() + sqlPartList.size())
                                 .arg(sqlVehicleList.size())
                                 .arg(sqlEquipList.size())
                                 .arg(sqlPartList.size()));
        return true;
    }
    else
    {
        m_db.rollback();
        QMessageBox::critical(nullptr, "插入失败", "部分数据插入异常，事务已回滚！");
        return false;
    }
}
