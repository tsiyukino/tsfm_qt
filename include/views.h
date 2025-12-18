#ifndef VIEWS_H
#define VIEWS_H

#include <QWidget>
#include <QLabel>
#include <QVBoxLayout>

class TagsView : public QWidget
{
    Q_OBJECT

public:
    explicit TagsView(QWidget *parent = nullptr) : QWidget(parent) {
        setStyleSheet("background-color: #ffffff;");
        QVBoxLayout *layout = new QVBoxLayout(this);
        layout->setAlignment(Qt::AlignCenter);
        QLabel *label = new QLabel("Tags View - Coming Soon", this);
        label->setStyleSheet("font-size: 24px; color: #666666;");
        layout->addWidget(label);
    }
};

class SettingsView : public QWidget
{
    Q_OBJECT

public:
    explicit SettingsView(QWidget *parent = nullptr) : QWidget(parent) {
        setStyleSheet("background-color: #ffffff;");
        QVBoxLayout *layout = new QVBoxLayout(this);
        layout->setAlignment(Qt::AlignCenter);
        QLabel *label = new QLabel("Settings View - Coming Soon", this);
        label->setStyleSheet("font-size: 24px; color: #666666;");
        layout->addWidget(label);
    }
};

#endif // VIEWS_H
