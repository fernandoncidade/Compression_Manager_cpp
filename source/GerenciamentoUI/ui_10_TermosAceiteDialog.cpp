// SPDX-License-Identifier: AGPL-3.0-only
#include "ui_10_TermosAceiteDialog.hpp"
#include "ui_05_OpcoesSobre.hpp"
#include "source/utils/ApplicationPathUtils.hpp"
#include "source/utils/CaminhoPersistenteUtils.hpp"
#include "source/utils/LogManager.hpp"

#include <QCheckBox>
#include <QComboBox>
#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QGuiApplication>
#include <QHBoxLayout>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QPushButton>
#include <QSaveFile>
#include <QTabWidget>
#include <QTextBrowser>
#include <QTranslator>
#include <QVBoxLayout>

namespace {

QString fallback_eula_resumo() {
    return TermosAceiteDialog::tr(
        "LICENÇA DE USO DE USUÁRIO FINAL (EULA) — COMPRESSION MANAGER\n"
        "Versão 2026.12.1.0\n\n"
        "Este software gratuito é fornecido \"NO ESTADO EM QUE SE ENCONTRA\" (\"AS IS\") como ferramenta "
        "utilitária auxiliar local para empacotamento, extração segura e teste de integridade.\n"
        "Mantenha cópias de segurança (backups) independentes dos seus arquivos críticos e execute o teste "
        "de integridade ('t') após operações relevantes.\n"
        "Consulte o arquivo EULA completo em assets/EULA/ e o código-fonte aberto sob GNU AGPLv3 (AGPL-3.0-only)."
    );
}

QString fallback_privacy_resumo() {
    return TermosAceiteDialog::tr(
        "POLÍTICA DE PRIVACIDADE — COMPRESSION MANAGER\n"
        "Versão 2026.12.1.0\n\n"
        "O COMPRESSION MANAGER opera 100% localmente e offline, sem telemetria própria, contas ou coleta de dados "
        "pessoais identificáveis. Preferências e logs permanecem exclusivamente em %LOCALAPPDATA%\\CompressionManager\\."
    );
}

QString localizar_qm_idioma(const QString& idioma) {
    const QString qmFile = QStringLiteral("manager_compression_%1.qm").arg(idioma);
    const QString appDir = QCoreApplication::applicationDirPath();
    const QString basePath = get_app_base_path();
    const QStringList candidates = {
        QDir(appDir).filePath(QStringLiteral("translations/") + qmFile),
        QDir(basePath).filePath(QStringLiteral("translations/") + qmFile),
        QDir(basePath).filePath(QStringLiteral("source/language/translations/") + qmFile),
        QDir(appDir).filePath(QStringLiteral("language/translations/") + qmFile),
        QDir(appDir).filePath(QStringLiteral("../source/language/translations/") + qmFile)
    };
    for (const QString& candidate : candidates) {
        if (QFile::exists(candidate)) {
            return candidate;
        }
    }
    return QString();
}

} // namespace

TermosAceiteDialog::TermosAceiteDialog(QWidget* parent, const QString& idiomaInicial)
    : QDialog(parent),
      m_idiomaAtual(idiomaInicial == QLatin1String("en_US") ? QStringLiteral("en_US") : QStringLiteral("pt_BR"))
{
    setWindowFlags(Qt::Window | Qt::WindowTitleHint | Qt::WindowSystemMenuHint |
                   Qt::WindowMinMaxButtonsHint | Qt::WindowCloseButtonHint);
    setModal(true);
    setMinimumSize(680, 480);
    resize(840, 580);

    OpcoesSobre::carregar_textos_sobre();

    auto* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(10);

    auto* headerLayout = new QHBoxLayout();
    m_titleLabel = new QLabel(this);
    m_titleLabel->setWordWrap(true);
    headerLayout->addWidget(m_titleLabel, 1);

    m_languageLabel = new QLabel(this);
    m_languageCombo = new QComboBox(this);
    m_languageCombo->addItem(QStringLiteral("Português (Brasil)"), QStringLiteral("pt_BR"));
    m_languageCombo->addItem(QStringLiteral("English (US)"), QStringLiteral("en_US"));
    m_languageCombo->setCurrentIndex(m_idiomaAtual == QLatin1String("en_US") ? 1 : 0);

    headerLayout->addWidget(m_languageLabel);
    headerLayout->addWidget(m_languageCombo);
    mainLayout->addLayout(headerLayout);

    m_noticeLabel = new QLabel(this);
    m_noticeLabel->setWordWrap(true);
    m_noticeLabel->setStyleSheet(QStringLiteral("QLabel { padding: 6px; border: 1px solid palette(mid); border-radius: 4px; }"));
    mainLayout->addWidget(m_noticeLabel);

    m_tabs = new QTabWidget(this);
    m_eulaBrowser = new QTextBrowser(m_tabs);
    m_eulaBrowser->setReadOnly(true);
    m_eulaBrowser->setOpenExternalLinks(true);

    m_privacyBrowser = new QTextBrowser(m_tabs);
    m_privacyBrowser->setReadOnly(true);
    m_privacyBrowser->setOpenExternalLinks(true);

    m_tabs->addTab(m_eulaBrowser, QString());
    m_tabs->addTab(m_privacyBrowser, QString());
    mainLayout->addWidget(m_tabs, 1);

    m_acceptCheckBox = new QCheckBox(this);
    m_acceptCheckBox->setChecked(false);
    mainLayout->addWidget(m_acceptCheckBox);

    auto* btnLayout = new QHBoxLayout();
    btnLayout->addStretch(1);

    m_declineButton = new QPushButton(this);
    m_acceptButton = new QPushButton(this);
    m_acceptButton->setEnabled(false);
    m_acceptButton->setDefault(true);

    btnLayout->addWidget(m_declineButton);
    btnLayout->addWidget(m_acceptButton);
    mainLayout->addLayout(btnLayout);

    connect(m_acceptCheckBox, &QCheckBox::toggled, m_acceptButton, &QPushButton::setEnabled);
    connect(m_acceptButton, &QPushButton::clicked, this, &QDialog::accept);
    connect(m_declineButton, &QPushButton::clicked, this, &QDialog::reject);
    connect(m_languageCombo, qOverload<int>(&QComboBox::currentIndexChanged), this, [this](int idx) {
        const QString lang = m_languageCombo->itemData(idx).toString();
        if (!lang.isEmpty()) {
            atualizar_idioma(lang);
        }
    });

    aplicar_tradutor_dialogo();
    atualizar_textos();
}

TermosAceiteDialog::~TermosAceiteDialog() {
    if (m_localTranslator && QCoreApplication::instance()) {
        QCoreApplication::removeTranslator(m_localTranslator.get());
    }
}

void TermosAceiteDialog::aplicar_tradutor_dialogo() {
    if (m_localTranslator && QCoreApplication::instance()) {
        QCoreApplication::removeTranslator(m_localTranslator.get());
        m_localTranslator.reset();
    }
    const QString qmPath = localizar_qm_idioma(m_idiomaAtual);
    if (!qmPath.isEmpty()) {
        auto trObj = std::make_unique<QTranslator>();
        if (trObj->load(qmPath)) {
            QCoreApplication::installTranslator(trObj.get());
            m_localTranslator = std::move(trObj);
        }
    }
}

void TermosAceiteDialog::atualizar_idioma(const QString& codigoIdioma) {
    m_idiomaAtual = (codigoIdioma == QLatin1String("en_US")) ? QStringLiteral("en_US") : QStringLiteral("pt_BR");
    if (m_languageCombo) {
        const int targetIdx = (m_idiomaAtual == QLatin1String("en_US")) ? 1 : 0;
        if (m_languageCombo->currentIndex() != targetIdx) {
            m_languageCombo->blockSignals(true);
            m_languageCombo->setCurrentIndex(targetIdx);
            m_languageCombo->blockSignals(false);
        }
    }
    aplicar_tradutor_dialogo();
    atualizar_textos();
}

void TermosAceiteDialog::atualizar_textos() {
    const bool isPt = (m_idiomaAtual != QLatin1String("en_US"));

    setWindowTitle(tr("Termos de Uso (EULA) e Política de Privacidade — Compression Manager"));
    m_titleLabel->setText(tr("<b>Bem-vindo ao COMPRESSION MANAGER</b>"));
    m_languageLabel->setText(tr("Idioma:"));
    m_noticeLabel->setText(tr(
        "<b>Aviso Importante (Uso Gratuito, Privacidade e Backups):</b> Este aplicativo gratuito opera 100% offline em seu "
        "computador como ferramenta auxiliar para empacotamento, extração e verificação de integridade. "
        "Mantenha sempre cópias de segurança (backups) independentes dos seus arquivos importantes e utilize o teste "
        "de integridade ('t') após compactações críticas. A Microsoft não presta suporte ao cliente nem cobre este aplicativo "
        "sob a Política de Privacidade da Microsoft."
    ));
    m_tabs->setTabText(0, tr("Licença de Uso (EULA)"));
    m_tabs->setTabText(1, tr("Política de Privacidade"));
    m_acceptCheckBox->setText(tr("Li e concordo integralmente com o EULA Oficial e a Política de Privacidade."));
    m_acceptButton->setText(tr("Aceitar e Continuar"));
    m_declineButton->setText(tr("Recusar e Sair"));

    const QString eulaText = isPt ? OpcoesSobre::LICENSE_TEXT_PT_BR : OpcoesSobre::LICENSE_TEXT_EN_US;
    const QString privacyText = isPt ? OpcoesSobre::Privacy_Policy_pt_BR : OpcoesSobre::Privacy_Policy_en_US;

    m_eulaBrowser->setPlainText(!eulaText.trimmed().isEmpty() ? eulaText : fallback_eula_resumo());
    m_privacyBrowser->setPlainText(!privacyText.trimmed().isEmpty() ? privacyText : fallback_privacy_resumo());
}

QString TermosAceiteDialog::caminho_arquivo_aceite() {
    return QDir(obter_caminho_persistente()).filePath(QStringLiteral("eula_consent.json"));
}

bool TermosAceiteDialog::termos_aceitos(const QString& versaoEsperada) {
    QFile file(caminho_arquivo_aceite());
    if (!file.exists() || !file.open(QIODevice::ReadOnly)) {
        return false;
    }
    const QByteArray raw = file.readAll();
    file.close();

    QJsonParseError err{};
    const QJsonDocument doc = QJsonDocument::fromJson(raw, &err);
    if (err.error != QJsonParseError::NoError || !doc.isObject()) {
        return false;
    }

    const QJsonObject obj = doc.object();
    if (!obj.value(QStringLiteral("accepted")).toBool(false)) {
        return false;
    }
    if (!versaoEsperada.isEmpty()) {
        return obj.value(QStringLiteral("eula_version")).toString() == versaoEsperada;
    }
    return true;
}

bool TermosAceiteDialog::registrar_aceite(const QString& versao, const QString& idioma) {
    QJsonObject obj;
    obj.insert(QStringLiteral("accepted"), true);
    obj.insert(QStringLiteral("eula_version"), versao);
    obj.insert(QStringLiteral("language"), idioma);
    obj.insert(QStringLiteral("accepted_at_utc"), QDateTime::currentDateTimeUtc().toString(Qt::ISODate));

    QSaveFile out(caminho_arquivo_aceite());
    if (!out.open(QIODevice::WriteOnly | QIODevice::Text)) {
        LogManager::error(QStringLiteral("Falha ao abrir arquivo de aceite para gravação: %1").arg(caminho_arquivo_aceite()));
        return false;
    }
    out.write(QJsonDocument(obj).toJson(QJsonDocument::Indented));
    if (!out.commit()) {
        LogManager::error(QStringLiteral("Falha ao confirmar gravação atômica do aceite: %1").arg(caminho_arquivo_aceite()));
        return false;
    }
    return true;
}

bool TermosAceiteDialog::garantir_aceite_inicial(QWidget* parent,
                                                 const QString& idiomaInicial,
                                                 QString* idiomaSelecionado) {
    if (termos_aceitos()) {
        return true;
    }

    if (QGuiApplication::platformName() == QLatin1String("offscreen") ||
        qEnvironmentVariableIntValue("CM_SKIP_EULA_MODAL") == 1) {
        return true;
    }

    TermosAceiteDialog dlg(parent, idiomaInicial);
    if (dlg.exec() == QDialog::Accepted) {
        const QString chosenLang = dlg.idiomaAtual();
        registrar_aceite(QString::fromUtf8(kVersaoTermosAtual), chosenLang);
        if (idiomaSelecionado) {
            *idiomaSelecionado = chosenLang;
        }
        return true;
    }

    return false;
}
