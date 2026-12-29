#include "mycursach.h"
#include "ui_mycursach.h"
#include <QPainter>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QLineF>
#include <QMenu>
#include <QMenuBar>
#include <QFile>
#include <QTextStream>
#include <QStringList>
#include <QFileDialog>
#include <QMessageBox>
#include <algorithm> // std::find
#include "Circle.h"
#include "Rectangle.h"
#include "Line.h"

mycursach::mycursach(QWidget* parent)
    : QMainWindow(parent)
    , ui(new Ui::mycursachClass)
{
    ui->setupUi(this);

    // Меню "Файл" создаём кодом
    QMenu* fileMenu = ui->menuBar->addMenu("Файл");

    QAction* openAction = fileMenu->addAction("Открыть...");
    openAction->setShortcut(QKeySequence::Open); // Ctrl+O
    connect(openAction, &QAction::triggered, this, &mycursach::openFile);

    QAction* saveAction = fileMenu->addAction("Сохранить...");
    saveAction->setShortcut(QKeySequence::Save); // Ctrl+S
    connect(saveAction, &QAction::triggered, this, &mycursach::saveFile);

    ui->statusBar->showMessage("Клавиши: 1 - круг, 2 - прямоугольник, 3 - линия, 4 - выделение, Delete - удалить. Фигура: круг");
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

// Фигуры, нарисованные позже, лежат сверху, поэтому ищем с конца
Shape* mycursach::shapeAt(const QPoint& point) const
{
    for (auto it = m_shapes.rbegin(); it != m_shapes.rend(); ++it)
    {
        if ((*it)->contains(point))
            return *it;
    }
    return nullptr;
}

// Фабрика фигур: первое слово строки говорит, какой класс создать
Shape* mycursach::shapeFromText(const QString& line) const
{
    QStringList parts = line.simplified().split(' '); // делим строку на слова
    if (parts.size() < 2)
        return nullptr;

    QString type = parts.first();  // первое слово - тип
    QColor color(parts.last());    // последнее слово - цвет
    if (!color.isValid())
        return nullptr;

    // Всё, что между ними, - числа
    std::vector<int> n;
    for (int i = 1; i < parts.size() - 1; ++i)
    {
        bool ok = false;
        n.push_back(parts[i].toInt(&ok));
        if (!ok)
            return nullptr;
    }

    Shape* shape = nullptr;
    if (type == "Circle" && n.size() == 3)
        shape = new Circle(QPoint(n[0], n[1]), n[2]);
    else if (type == "Rectangle" && n.size() == 4)
        shape = new Rectangle(QPoint(n[0], n[1]), QPoint(n[2], n[3]));
    else if (type == "Line" && n.size() == 4)
        shape = new Line(QPoint(n[0], n[1]), QPoint(n[2], n[3]));

    if (shape != nullptr)
        shape->setColor(color);

    return shape;
}

void mycursach::saveFile()
{
    QString path = QFileDialog::getSaveFileName(this, "Сохранить рисунок", "", "Рисунок (*.txt)");
    if (path.isEmpty())
        return; // пользователь нажал "Отмена"

    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QMessageBox::warning(this, "Ошибка", "Не удалось сохранить файл");
        return;
    }

    QTextStream out(&file);
    for (Shape* shape : m_shapes)
    {
        out << shape->toText() << "\n"; // полиморфизм: каждая фигура сама знает свой формат
    }

    ui->statusBar->showMessage("Рисунок сохранён");
}

void mycursach::openFile()
{
    QString path = QFileDialog::getOpenFileName(this, "Открыть рисунок", "", "Рисунок (*.txt)");
    if (path.isEmpty())
        return;

    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QMessageBox::warning(this, "Ошибка", "Не удалось открыть файл");
        return;
    }

    // Сначала читаем во временный массив, чтобы не потерять рисунок из-за плохого файла
    std::vector<Shape*> loaded;
    QTextStream in(&file);
    while (!in.atEnd())
    {
        QString line = in.readLine();
        if (line.trimmed().isEmpty())
            continue;

        Shape* shape = shapeFromText(line);
        if (shape == nullptr)
        {
            for (Shape* s : loaded)
                delete s;
            QMessageBox::warning(this, "Ошибка", "Неправильная строка в файле: " + line);
            return;
        }
        loaded.push_back(shape);
    }

    // Удаляем старые фигуры и ставим загруженные
    for (Shape* shape : m_shapes)
        delete shape;
    delete m_preview;

    m_shapes = loaded;
    m_preview = nullptr;
    m_selected = nullptr; // старые указатели больше недействительны
    m_drawing = false;
    m_dragging = false;

    update();
    ui->statusBar->showMessage("Рисунок загружен");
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

    // Рамка вокруг выделенной фигуры
    if (m_selected != nullptr)
    {
        painter.setPen(QPen(Qt::blue, 1, Qt::DashLine));
        painter.setBrush(Qt::NoBrush); // иначе рамка закрасит фигуру
        painter.drawRect(m_selected->boundingRect().adjusted(-5, -5, 5, 5)); // с отступом 5 пикселей
    }
}

void mycursach::keyPressEvent(QKeyEvent* event)
{
    if (m_drawing || m_dragging)
        return; // не меняем режим посреди рисования или перетаскивания

    switch (event->key())
    {
    case Qt::Key_1:
        m_currentType = ShapeType::Circle;
        m_selectMode = false;
        m_selected = nullptr; // при рисовании выделение снимаем
        update();
        ui->statusBar->showMessage("Фигура: круг");
        break;
    case Qt::Key_2:
        m_currentType = ShapeType::Rectangle;
        m_selectMode = false;
        m_selected = nullptr; // при рисовании выделение снимаем
        update();
        ui->statusBar->showMessage("Фигура: прямоугольник");
        break;
    case Qt::Key_3:
        m_currentType = ShapeType::Line;
        m_selectMode = false;
        m_selected = nullptr; // при рисовании выделение снимаем
        update();
        ui->statusBar->showMessage("Фигура: линия");
        break;
    case Qt::Key_4:
        m_selectMode = true;
        ui->statusBar->showMessage("Режим выделения: клик - выбрать, тянуть - двигать, Delete - удалить");
        break;
    case Qt::Key_Delete:
        if (m_selected != nullptr)
        {
            // Сначала убираем указатель из вектора, потом удаляем сам объект
            m_shapes.erase(std::find(m_shapes.begin(), m_shapes.end(), m_selected));
            delete m_selected;
            m_selected = nullptr;
            update();
        }
        break;
    default:
        QMainWindow::keyPressEvent(event); // остальные клавиши обрабатывает Qt как обычно
    }
}

void mycursach::mousePressEvent(QMouseEvent* event)
{
    if (event->button() != Qt::LeftButton)
        return; // реагируем только на левую кнопку

    if (m_selectMode)
    {
        QPoint pos = event->position().toPoint();
        m_selected = shapeAt(pos); // клик по пустому месту снимает выделение
        m_dragging = (m_selected != nullptr);
        m_lastMousePos = pos;
        update();
        return;
    }

    m_startPoint = event->position().toPoint(); // запоминаем точку начала
    m_drawing = true;
}

void mycursach::mouseMoveEvent(QMouseEvent* event)
{
    if (m_dragging)
    {
        QPoint pos = event->position().toPoint();
        QPoint delta = pos - m_lastMousePos; // на сколько сдвинулась мышь
        m_selected->moveBy(delta.x(), delta.y());
        m_lastMousePos = pos;
        update();
        return;
    }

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
    if (m_dragging && event->button() == Qt::LeftButton)
    {
        m_dragging = false; // фигура остаётся выделенной
        return;
    }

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