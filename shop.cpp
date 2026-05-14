#include "shop.h"

shop::shop()
{
    sunnum = 200;
    counter = 0;
    time = int(7.0 * 1000 / 33);
    card *car = nullptr;
    for (int i = 0; i < card::name.size(); ++i)
    {
        car = new card(card::name[i]);
        car->setParentItem(this);
        car->setPos(-157 + 65 * i, -2);
    }//控制卡片摆放
}

QRectF shop::boundingRect() const
{
    return QRectF(-270, -45, 540, 90);
}//返回shop图形项的边界矩形

void shop::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(option)
    Q_UNUSED(widget)
    painter->drawPixmap(QRect(-270, -45, 540, 90), QPixmap(":/new/prefix1/Shop.png"));
    QFont font;
    font.setPointSizeF(15);
    painter->setFont(font);
    painter->drawText(QRectF(-255, 18, 65, 22), Qt::AlignCenter, QString::number(sunnum));
}//界面设置

void shop::advance(int phase)
{
    if (!phase)
        return;
    update();
    if (++counter >= time)
    {
        counter = 0;
        scene()->addItem(new sun);
    }
}//检查计时器，模拟阳光的产生

void shop::addPlant(QString s, QPointF pos)//查位置有无植物，扣除阳光
{
    QList<QGraphicsItem *> items = scene()->items(pos);
    foreach (QGraphicsItem *item, items)
        if (item->type() == plant::Type)
            return;
    sunnum -= card::cost[card::map[s]];
    plant *pl = nullptr;
    switch (card::map[s])//用switch语句创建植物
    {
    case 0:
        pl = new sunflower; break;
    case 1:
        pl = new pea; break;
    case 2:
        pl = new cherry; break;
    case 3:
        pl = new wallnut; break;
    case 4:
        pl = new snowpea; break;
    case 5:
        pl = new potato; break;
    case 6:
        pl = new repeater; break;
    }
    pl->setPos(pos);
    scene()->addItem(pl);//为植物对象设置位置pos并添加到场景中
    QList<QGraphicsItem *> child = childItems();
    foreach (QGraphicsItem *item, child)//循环遍历每个item
    {
        card *car = qgraphicsitem_cast<card *>(item);//将图形项item转换为card类型对象指针car,用于后续操作卡片相关属性
        if (car->text == s)
            car->counter = 0;//重置冷却时间
    }
    counter = 0;//重置计数器
}

