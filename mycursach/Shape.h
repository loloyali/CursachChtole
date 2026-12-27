#pragma once
#include <QPainter> //Подкл. кисточку
#include <QPoint>  //Подкл. точку
#include <QRect>   //Подкл. прямоугольник (для рамки выделения)

class Shape
{
public:
	virtual ~Shape() = default; // Правильный виртуал деструктор

	virtual void draw(QPainter* painter) const = 0; //рис.настоящ. кисточкой

	virtual bool contains(const QPoint& point) const = 0; //проверка, находится ли точка внутри фигуры

	virtual void moveBy(int dx, int dy) = 0; //сдвинуть фигуру на dx и dy пикселей

	virtual QRect boundingRect() const = 0; //описанный прямоугольник, по нему рисуем рамку
};
