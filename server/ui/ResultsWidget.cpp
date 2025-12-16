#include "ResultsWidget.h"
#include "ui_ResultsWidget.h"
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include <QDateTime>

ResultsWidget::ResultsWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ResultsWidget)
    , m_currentData(nullptr)
{
    ui->setupUi(this);
    setAttribute(Qt::WA_StyledBackground, true);

    // Налаштовуємо таблицю результатів
    ui->tableResults->setColumnCount(3);
    ui->tableResults->setHorizontalHeaderLabels({"Giver", "→", "Receiver"});
    ui->tableResults->horizontalHeader()->setStretchLastSection(true);
    ui->tableResults->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableResults->setSelectionMode(QAbstractItemView::NoSelection);
}

ResultsWidget::~ResultsWidget() {
    delete ui;
}

void ResultsWidget::displayResults(SharedMemoryState* shm) {
    if (!shm) return;

    m_currentData = shm;

    // Очищаємо таблицю
    ui->tableResults->setRowCount(0);

    // Додаємо пари
    for (int i = 0; i < shm->count; ++i) {
        int row = ui->tableResults->rowCount();
        ui->tableResults->insertRow(row);

        QString giver = shm->participants[i].name;
        QString receiver = shm->participants[i].targetName;

        ui->tableResults->setItem(row, 0, new QTableWidgetItem(giver));
        ui->tableResults->setItem(row, 1, new QTableWidgetItem("→"));
        ui->tableResults->setItem(row, 2, new QTableWidgetItem(receiver));
    }

    ui->labelSuccess->setText("✅ Shuffling completed successfully!");
}

void ResultsWidget::on_btnSaveLog_clicked() {
    if (!m_currentData) return;

    // Відкриваємо діалог збереження файлу
    QString fileName = QFileDialog::getSaveFileName(this,
                                                    "Save Shuffle Results",
                                                    QDir::homePath() + "/secret_santa_results.txt",
                                                    "Text Files (*.txt)");

    if (fileName.isEmpty()) return;

    // Пишемо в файл
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "Error", "Failed to save file!");
        return;
    }

    QTextStream out(&file);
    out << "=================================\n";
    out << "SECRET SANTA SHUFFLE RESULTS\n";
    out << "=================================\n";
    out << "Event: " << m_currentData->eventName << "\n";
    out << "Price Limit: $" << m_currentData->priceLimit << "\n";
    out << "Date: " << QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss") << "\n";
    out << "=================================\n\n";

    for (int i = 0; i < m_currentData->count; ++i) {
        out << QString("%1. %2 → %3\n")
                   .arg(i + 1)
                   .arg(m_currentData->participants[i].name)
                   .arg(m_currentData->participants[i].targetName);

        out << "   Wishlist: " << m_currentData->participants[i].wishlist << "\n\n";
    }

    file.close();

    QMessageBox::information(this, "Success",
                             "Results saved to:\n" + fileName);
}
