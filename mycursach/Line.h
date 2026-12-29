#pragma once
#include "Shape.h"

class Line : public Shape
{
private:
	QPoint m_p1; // Начало отрезка
	QPoint m_p2; // Конец отрезка

public:
	Line(const QPoint& p1, const QPoint& p2);

	void draw(QPainter* painter) const override;
	bool contains(const QPoint& point) const override;
	void moveBy(int dx, int dy) override;
	QRect boundingRect() const override;
	QString toText() const override; // строка для файла
};

