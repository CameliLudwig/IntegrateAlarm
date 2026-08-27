#ifndef TEXT_H
#define TEXT_H

#include <QMainWindow>

namespace Ui {
class text;
}

class text : public QMainWindow
{
    Q_OBJECT

public:
    explicit text(QWidget *parent = nullptr);
    ~text();

private:
    Ui::text *ui;
};

#endif // TEXT_H
