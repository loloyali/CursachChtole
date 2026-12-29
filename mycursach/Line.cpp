#include "Line.h"

Line::Line(const QPoint& p1, const QPoint& p2)
	: m_p1(p1), m_p2(p2)
{
	m_color = Qt::red; // цвет по умолчанию
}

void Line::draw(QPainter* painter) const
{
	painter->setPen(QPen(m_color, 3));
	painter->drawLine(m_p1, m_p2);
}

// У линии нет "внутри", поэтому считаем, что точка принадлежит ей,
// если лежит не дальше 5 пикселей от отрезка
bool Line::contains(const QPoint& point) const
{
	QPointF a = m_p1;
	QPointF b = m_p2;
	QPointF p = point;
	QPointF ab = b - a;

	double len2 = ab.x() * ab.x() + ab.y() * ab.y(); // квадрат длины отрезка
	double t = 0.0;
	if (len2 > 0.0)
		t = qBound(0.0, QPointF::dotProduct(p - a, ab) / len2, 1.0); // проекция точки на отрезок

	QPointF closest = a + ab * t; // ближайшая к точке точка отрезка
	QPointF d = p - closest;
	return (d.x() * d.x() + d.y() * d.y()) <= 25.0; // 5 * 5
}

void Line::moveBy(int dx, int dy)
{
	// Сдвигаем оба конца отрезка на одно и то же расстояние
	m_p1 += QPoint(dx, dy);
	m_p2 += QPoint(dx, dy);
}

QRect Line::boundingRect() const
{
	return QRect(m_p1, m_p2).normalized();
}

// Формат: Line x1 y1 x2 y2 цвет
QString Line::toText() const
{
	return QString("Line %1 %2 %3 %4 %5")
		.arg(m_p1.x()).arg(m_p1.y())
		.arg(m_p2.x()).arg(m_p2.y()).arg(m_color.name());
}
