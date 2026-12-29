#include "Circle.h"

// Конструктор класса Circle, который принимает центр круга и радиус в качестве параметров
Circle::Circle(const QPoint& center, int radius)
	: m_center(center), m_radius(radius) // Cохраняем центр  и радиус в переменные
{
	m_color = Qt::green; // цвет по умолчанию
}

// Метод для рисования круга с использованием QPainter
void Circle::draw(QPainter* painter) const
{
	//Настройка кисти для рисования круга
	painter->setPen(QPen(Qt::black, 2)); // Устанавливаем цвет и толщину линии

	painter->setBrush(m_color); // Устанавливаем цвет заливки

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

void Circle::moveBy(int dx, int dy)
{
	m_center += QPoint(dx, dy); // двигаем только центр, радиус не меняется
}

QRect Circle::boundingRect() const
{
	return QRect(m_center.x() - m_radius, m_center.y() - m_radius, 2 * m_radius, 2 * m_radius);
}

// Формат: Circle x y радиус цвет
QString Circle::toText() const
{
	return QString("Circle %1 %2 %3 %4")
		.arg(m_center.x()).arg(m_center.y()).arg(m_radius).arg(m_color.name());
}
