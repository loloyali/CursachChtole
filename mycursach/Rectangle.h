#pragma once
#include "Shape.h"
#include <QRect>

class Rectangle : public Shape
{
private:
	QRect m_rect; // Прямоугольник

public:
	// Принимает два противоположных угла (где нажали и где сейчас мышь)
	Rectangle(const QPoint& p1, const QPoint& p2);

	void draw(QPainter* painter) const override;
	bool contains(const QPoint& point) const override;
};
