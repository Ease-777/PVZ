# 高级语言程序设计大作业实验报告

## 一. 作业题目
用Qt实现植物大战僵尸

## 二. 开发软件
Qt Creator / C++

## 三. 课题要求
1. 面向对象编程思想。
2. 实现植物与僵尸的动态交互。
3. 核心算法的设计与实现。

## 四. 主要流程

### 1． 整体流程
架构搭建：Game类管理游戏核心数据与逻辑，负责游戏流程控制，如关卡初始化、僵尸和植物状态、阳光管理等。Mainwindow类,通过Mainwindow.ui进行可视化页面设计,呈现游戏场景和信息。
模块设计：定义Plant基类（含豌豆射手、樱桃炸弹等子类），各子类继承并实现其功能；定义Zombie基类（含基础僵尸、路障僵尸等子类），不同子类生命值和速度等参数均有差异。
界面交互、资源管理：玩家通过鼠标点击与游戏交互，Shop、Card类实现商店和卡片功能,用户可以管理植物卡片的购买和使用。


### 2． 算法或公式
*   **（1）时间间隔计算**
   addZombie函数中，static int maxtime = 20 * 1000 / 33;将20秒按照33毫秒的帧率进行换算，得到基准时间值maxtime,用于后续计算僵尸生成的时间间隔。time = qrander.generate() % (2 * maxtime / 3) + maxtime / 3;生成随机数使僵尸生成有随机性。
*   **（2）僵尸类型随机生成算法**
*   int type = qrander.generate() % 100;
if (type < 40)
            zom = new basiczombie;
        else if (type < 70)
            zom = new ConeZombie;
        else if (type < 80)
            zom = new BucketZombie;
        else if (type < 90)
            zom = new ScreenZombie;
        else
            zom = new FootballZombie;
通过不同type确定不同僵尸种类。

*   **（3）僵尸属性相关公式**
*   atk = 100 * 33 / 1000;每秒攻击100点
speed = 5.0 * 33 / 1000;速度为5.0像素/秒

*   **（4）碰撞检测算法**
*   return other->type()== plant::Type && qFuzzyCompare(other->y(), y()) && qAbs(other->x() - x()) < 30;通过判断碰撞对象是否为植物类型，并在y轴坐标相近，x轴坐标相差小于30时判定碰撞。
*   **（5）僵尸状态与动画处理算法**
僵尸hp<=0时，i 如果基础僵尸的状态小于2，表示处于死亡状态，将状态设置为2（死亡），并设置死亡和头部掉落图像。(mQMovie->currentFrameNumber() == mQMovie->frameCount() - 1)播放完后删除僵尸对象。
僵尸和其他图形项发生碰撞(!items.isEmpty())时，减少碰撞植物的生命值pl->hp -= atk;
当僵尸未发生碰撞，处于行走状态（state!=0）时，更新状态（state=0）,设置行走动画，根据setX(x() – speed更新位置。

## 五. 单元测试
对核心实体类（Plant, Zombie）的初始化、动作切换以及子弹与僵尸的碰撞伤害逻辑进行了验证，确保游戏逻辑运行稳定。

## 六. 收获
1.  **资源管理**
   将项目代码按功能划分为多个模块，使代码层次清晰；对图片、音效等资源的加载与应用，体会到合理资源管理的重要性。
2.  **内存管理**
   在类的析构函数（如game::~game、zombie::~zombie、plant::~plant）中手动释放动态分配的内存（如delete mQSound、delete mQMovie）,防止内存泄漏。
3.  **信号与槽机制**
   使用Qt的信号与槽机制，连接定时器timeout信号与对应槽函数（如advance、addZombie、check）,实现游戏逻辑时间自动触发和处理，是Qt框架事件驱动变成的核心体现。
4.  **场景与视图设置**
   通过QGraphicsScene和QGraphicsView搭建游戏图形框架。设置场景大小、显示范围，并将各种游戏元素添加到场景中，再通过试图进行展示，学习到了图形框架在构建游戏界面时的重要性。
