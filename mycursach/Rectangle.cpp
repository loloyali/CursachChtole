#include "Rectangle.h"

Rectangle::Rectangle(const QPoint& p1, const QPoint& p2)
	: m_rect(QRect(p1, p2).normalized()) // normalized() позволяет тянуть мышь в любую сторону
{
}

void Rectangle::draw(QPainter* painter) const
{
	painter->setPen(QPen(Qt::black, 2));
	painter->setBrush(Qt::cyan);
	painter->drawRect(m_rect);
}

bool Rectangle::contains(const QPoint& point) const
{
	return m_rect.contains(point); // готовый метод Qt
}