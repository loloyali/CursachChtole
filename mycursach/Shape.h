#pragma once
#include <QPainter> //Подкл. кисточку
#include <QPoint>  //Подкл. точку
class Shape
{
public:
	virtual ~Shape() = default; // Правильный виртуал деструктор

	virtual void draw(QPainter* painter) const = 0; //рис.настоящ. кисточкой

	virtual bool contains(const QPoint& point) const = 0; //проверка, находится ли точка внутри фигуры
};