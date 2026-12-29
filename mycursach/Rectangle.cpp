#include "Rectangle.h"

Rectangle::Rectangle(const QPoint& p1, const QPoint& p2)
	: m_rect(QRect(p1, p2).normalized()) // normalized() позволяет тянуть мышь в любую сторону
{
	m_color = Qt::cyan; // цвет по умолчанию
}

void Rectangle::draw(QPainter* painter) const
{
	painter->setPen(QPen(Qt::black, 2));
	painter->setBrush(m_color);
	painter->drawRect(m_rect);
}

bool Rectangle::contains(const QPoint& point) const
{
	return m_rect.contains(point); // готовый метод Qt
}

void Rectangle::moveBy(int dx, int dy)
{
	m_rect.translate(dx, dy);
}

QRect Rectangle::boundingRect() const
{
	return m_rect;
}

// Формат: Rectangle x1 y1 x2 y2 цвет (левый верхний и правый нижний углы)
QString Rectangle::toText() const
{
	return QString("Rectangle %1 %2 %3 %4 %5")
		.arg(m_rect.left()).arg(m_rect.top())
		.arg(m_rect.right()).arg(m_rect.bottom()).arg(m_color.name());
}
