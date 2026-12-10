// SPDX-License-Identifier: AGPL-3.0-only
#pragma once

#include <QDialog>
#include <QString>
#include <memory>

class QCheckBox;
class QComboBox;
class QLabel;
class QPushButton;
class QTabWidget;
class QTextBrowser;
class QTranslator;

class TermosAceiteDialog : public QDialog {
    Q_OBJECT

public:
    static constexpr const char* kVersaoTermosAtual = "2026.12.1.0";

    explicit TermosAceiteDialog(QWidget* parent = nullptr,
                                const QString& idiomaInicial = QStringLiteral("pt_BR"));
    ~TermosAceiteDialog() override;

    QString idiomaAtual() const { return m_idiomaAtual; }
    QCheckBox* acceptCheckBox() const { return m_acceptCheckBox; }
    QPushButton* acceptButton() const { return m_acceptButton; }
    QPushButton* declineButton() const { return m_declineButton; }
    QComboBox* languageComboBox() const { return m_languageCombo; }

    static QString caminho_arquivo_aceite();
    static bool termos_aceitos(const QString& versaoEsperada = QString::fromUtf8(kVersaoTermosAtual));
    static bool registrar_aceite(const QString& versao = QString::fromUtf8(kVersaoTermosAtual),
                                 const QString& idioma = QStringLiteral("pt_BR"));
    static bool garantir_aceite_inicial(QWidget* parent = nullptr,
                                        const QString& idiomaInicial = QStringLiteral("pt_BR"),
                                        QString* idiomaSelecionado = nullptr);

public slots:
    void atualizar_idioma(const QString& codigoIdioma);

private:
    void aplicar_tradutor_dialogo();
    void atualizar_textos();

    QString m_idiomaAtual;
    std::unique_ptr<QTranslator> m_localTranslator;
    QLabel* m_titleLabel = nullptr;
    QLabel* m_languageLabel = nullptr;
    QComboBox* m_languageCombo = nullptr;
    QLabel* m_noticeLabel = nullptr;
    QTabWidget* m_tabs = nullptr;
    QTextBrowser* m_eulaBrowser = nullptr;
    QTextBrowser* m_privacyBrowser = nullptr;
    QCheckBox* m_acceptCheckBox = nullptr;
    QPushButton* m_acceptButton = nullptr;
    QPushButton* m_declineButton = nullptr;
};
