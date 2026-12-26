#pragma once // от копипаста

#include <QMainWindow> // Подключаем библ для работы с окном
#include <vector>      // Динам. массив
#include "Shape.h"     // Подключаем заголовочный файл Shape.h

QT_BEGIN_NAMESPACE
namespace Ui { class mycursachClass; } // Объявляем пространство имен для интерфейса
QT_END_NAMESPACE

// Какую фигуру рисуем сейчас
enum class ShapeType { Circle, Rectangle, Line };

class mycursach : public QMainWindow // Созд класс и наследуемся от QMainWindow
{
    Q_OBJECT // Макрос для поддержки сигналов и слотов в Qt

public:
    mycursach(QWidget* parent = nullptr);
    ~mycursach();

protected:
    void paintEvent(QPaintEvent* event) override;

    // обработка мыши
    void mousePressEvent(QMouseEvent* event) override;   // кнопку нажали
    void mouseMoveEvent(QMouseEvent* event) override;    // мышь двигают с зажатой кнопкой
    void mouseReleaseEvent(QMouseEvent* event) override; // кнопку отпустили

    // обработка клавиатуры: 1, 2, 3 выбирают тип фигуры
    void keyPressEvent(QKeyEvent* event) override;

private:
    // Создаёт фигуру текущего типа по двум точкам (начало и текущее положение мыши)
    Shape* createShape(const QPoint& start, const QPoint& current) const;

    Ui::mycursachClass* ui; // Указатель на интерфейс
    std::vector<Shape*> m_shapes; // Массив готовых фигур

    Shape* m_preview = nullptr; // Фигура, которую сейчас "тянем" (предпросмотр)
    QPoint m_startPoint;        // Точка нажатия
    bool m_drawing = false;     // true, пока кнопка мыши зажата
    ShapeType m_currentType = ShapeType::Circle; // Выбранный тип фигуры
};