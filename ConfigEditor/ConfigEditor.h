#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_ConfigEditor.h"

class ConfigEditor : public QMainWindow
{
    Q_OBJECT

public:
    ConfigEditor(QWidget *parent = nullptr);
    ~ConfigEditor();

private:
    Ui::ConfigEditorClass ui;
};

