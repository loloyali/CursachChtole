#include "mycursach.h"
#include "ui_mycursach.h"
#include <QPainter>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QLineF>
#include "Circle.h"
#include "Rectangle.h"
#include "Line.h"

mycursach::mycursach(QWidget* parent)
    : QMainWindow(parent)
    , ui(new Ui::mycursachClass)
{
    ui->setupUi(this);
    ui->statusBar->showMessage("Клавиши: 1 - круг, 2 - прямоугольник, 3 - линия. Фигура: круг");
}

mycursach::~mycursach()
{
    // Мы создавали фигуры через new, значит, их надо удалить через delete
    for (Shape* shape : m_shapes)
    {
        delete shape;
    }
    delete m_preview; // если пользователь закрыл окно посреди рисования (delete nullptr безопасен)
    delete ui;
}

// Единственное место, где программа знает про конкретные типы фигур
Shape* mycursach::createShape(const QPoint& start, const QPoint& current) const
{
    switch (m_currentType)
    {
    case ShapeType::Rectangle:
        return new Rectangle(start, current);
    case ShapeType::Line:
        return new Line(start, current);
    case ShapeType::Circle:
    default:
        // Радиус = расстояние от центра до текущего положения мыши
        int radius = static_cast<int>(QLineF(start, current).length());
        return new Circle(start, radius);
    }
}

void mycursach::paintEvent(QPaintEvent* event)
{
    QPainter painter(this);

    // Сначала рисуем все готовые фигуры
    for (Shape* shape : m_shapes)
    {
        shape->draw(&painter); // полиморфизм: вызовется draw() конкретной фигуры
    }

    // Потом поверх рисуем предпросмотр (если он есть)
    if (m_preview != nullptr)
    {
        m_preview->draw(&painter);
    }
}

void mycursach::keyPressEvent(QKeyEvent* event)
{
    if (m_drawing)
        return; // не меняем тип посреди рисования

    switch (event->key())
    {
    case Qt::Key_1:
        m_currentType = ShapeType::Circle;
        ui->statusBar->showMessage("Фигура: круг");
        break;
    case Qt::Key_2:
        m_currentType = ShapeType::Rectangle;
        ui->statusBar->showMessage("Фигура: прямоугольник");
        break;
    case Qt::Key_3:
        m_currentType = ShapeType::Line;
        ui->statusBar->showMessage("Фигура: линия");
        break;
    default:
        QMainWindow::keyPressEvent(event); // остальные клавиши обрабатывает Qt как обычно
    }
}

void mycursach::mousePressEvent(QMouseEvent* event)
{
    if (event->button() != Qt::LeftButton)
        return; // реагируем только на левую кнопку

    m_startPoint = event->position().toPoint(); // запоминаем точку начала
    m_drawing = true;
}

void mycursach::mouseMoveEvent(QMouseEvent* event)
{
    if (!m_drawing)
        return; // кнопка не зажата - ничего не делаем

    QPoint current = event->position().toPoint();

    // Старый предпросмотр удаляем и создаём новый фигуры выбранного типа
    delete m_preview;
    m_preview = createShape(m_startPoint, current);

    update(); // просим Qt перерисовать окно (вызовется paintEvent)
}

void mycursach::mouseReleaseEvent(QMouseEvent* event)
{
    if (!m_drawing || event->button() != Qt::LeftButton)
        return;

    m_drawing = false;

    if (m_preview != nullptr)
    {
        m_shapes.push_back(m_preview); // предпросмотр становится настоящей фигурой
        m_preview = nullptr;           // теперь им владеет m_shapes, а не m_preview
        update();
    }
}