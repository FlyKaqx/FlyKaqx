// R6 Operator Tool
#include <QApplication>
#include <QMainWindow>
#include <QTextEdit>
#include <QVBoxLayout>
#include <QPushButton>
#include <QFileDialog>
#include <QMessageBox>

class R6OperatorTool : public QMainWindow {
    Q_OBJECT

public:
    R6OperatorTool(QWidget *parent = nullptr) : QMainWindow(parent) {
        auto *centralWidget = new QWidget(this);
        setCentralWidget(centralWidget);

        auto *layout = new QVBoxLayout(centralWidget);
        textEdit = new QTextEdit(this);
        layout->addWidget(textEdit);

        auto *loadButton = new QPushButton("Load", this);
        connect(loadButton, &QPushButton::clicked, this, &R6OperatorTool::loadFile);
        layout->addWidget(loadButton);

        auto *saveButton = new QPushButton("Save", this);
        connect(saveButton, &QPushButton::clicked, this, &R6OperatorTool::saveFile);
        layout->addWidget(saveButton);

        setWindowTitle("R6 Operator Tool");
        resize(800, 600);
    }

private slots:
    void loadFile() {
        QString fileName = QFileDialog::getOpenFileName(this, "Open File", "", "Text Files (*.txt)");
        if (!fileName.isEmpty()) {
            QFile file(fileName);
            if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
                QTextStream in(&file);
                textEdit->setPlainText(in.readAll());
                file.close();
            } else {
                QMessageBox::warning(this, "Error", "Could not open file for reading.");
            }
        }
    }

    void saveFile() {
        QString fileName = QFileDialog::getSaveFileName(this, "Save File", "", "Text Files (*.txt)");
        if (!fileName.isEmpty()) {
            QFile file(fileName);
            if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
                QTextStream out(&file);
                out << textEdit->toPlainText();
                file.close();
            } else {
                QMessageBox::warning(this, "Error", "Could not open file for saving.");
            }
        }
    }

private:
    QTextEdit *textEdit;
};

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    R6OperatorTool window;
    window.show();
    return app.exec();
}