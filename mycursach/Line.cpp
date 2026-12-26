#include "Line.h"

Line::Line(const QPoint& p1, const QPoint& p2)
	: m_p1(p1), m_p2(p2)
{
}

void Line::draw(QPainter* painter) const
{
	painter->setPen(QPen(Qt::red, 3));
	painter->drawLine(m_p1, m_p2);
}

// ” линии нет "внутри", поэтому считаем, что точка принадлежит ей,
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
		t = qBound(0.0, QPointF::dotProduct(p - a, ab) / len2, 1.0); // проекци€ точки на отрезок

	QPointF closest = a + ab * t; // ближайша€ к точке точка отрезка
	QPointF d = p - closest;
	return (d.x() * d.x() + d.y() * d.y()) <= 25.0; // 5 * 5
}