#pragma once
#include "Shape.h"  // Подключаем родителя

class Circle : public Shape
{
private:
	QPoint m_center; // Центр круга
	int m_radius; // Radius

	// Конструктор (метод вызывающийся при рождении обьекта)
public:
	Circle(const QPoint& center, int radius);

	void draw(QPainter* painter) const override; // метод кисть
	bool contains(const QPoint& point) const override;
	void moveBy(int dx, int dy) override;
	QRect boundingRect() const override; // метод находится ли точка внутри фигуры
	QString toText() const override; // строка для файла
};