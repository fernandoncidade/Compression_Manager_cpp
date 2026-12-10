// SPDX-License-Identifier: AGPL-3.0-only
// MANUAL DO USUÁRIO — Compression Manager
// Versão: 2026.12.1.0 (1 de dezembro de 2026)

#pragma once

#include <QDialog>
#include <QString>

class QTextBrowser;
class QPushButton;

class ManualDialog : public QDialog {
    Q_OBJECT

public:
    explicit ManualDialog(QWidget* parent = nullptr, const QString& idioma = "pt_BR");
    ~ManualDialog() override = default;

    void atualizar_traducao(const QString& idioma);

protected:
    void changeEvent(QEvent* event) override;

private:
    QTextBrowser* browser = nullptr;
    QPushButton* ok_button = nullptr;
};

void exibir_manual(QWidget* app);
