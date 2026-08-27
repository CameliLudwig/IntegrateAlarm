#include "text.h"
#include "ui_text.h"

text::text(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::text)
{
    ui->setupUi(this);
}

text::~text()
{
    delete ui;
}
