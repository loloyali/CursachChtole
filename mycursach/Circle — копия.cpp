#include "Circle.h"

// Конструктор класса Circle, который принимает центр круга и радиус в качестве параметров
Circle::Circle(const QPoint& center, int radius)
	: m_center(center), m_radius(radius) // Cохраняем центр  и радиус в переменные
{
	//Здесь пусто ,потому что все сделанно в списке инициализации
}

// Метод для рисования круга с использованием QPainter
void Circle::draw(QPainter* painter) const
{
	//Настройка кисти для рисования круга
	painter->setPen(QPen(Qt::black, 2)); // Устанавливаем цвет и толщину линии

	painter->setBrush(Qt::green); // Устанавливаем цвет заливки

	painter->drawEllipse(m_center, m_radius, m_radius); // Рисуем круг с заданным центром и радиусом
}
bool Circle::contains(const QPoint& point) const
{
	//Ввчисл разницу коорд по X и Y 
	int dx = point.x() - m_center.x();
	int dy = point.y() - m_center.y();

	// Проверяем, находится ли точка внутри круга по гипотинузе
	return (dx * dx + dy * dy) <= (m_radius * m_radius); 
 }
