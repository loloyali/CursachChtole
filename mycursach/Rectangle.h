#pragma once
#include <QRect>
#include "Shape.h"

class Rectangle : public Shape
{
private:
	QRect m_rect; // Прямоугольник

public:
	Rectangle(const QPoint& p1, const QPoint& p2);

	void draw(QPainter* painter) const override;
	bool contains(const QPoint& point) const override;
	void moveBy(int dx, int dy) override;
	QRect boundingRect() const override;
	QString toText() const override; // строка для файла
};

