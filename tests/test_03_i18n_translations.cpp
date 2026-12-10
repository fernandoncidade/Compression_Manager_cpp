// SPDX-License-Identifier: AGPL-3.0-only
#include "test_common.hpp"

#include "source/GerenciamentoUI/ui_04_dialogTraducao.hpp"
#include "source/GerenciamentoUI/ui_10_TermosAceiteDialog.hpp"
#include "source/language/tr_01_gerenciadorTraducao.hpp"
#include "source/utils/CaminhoPersistenteUtils.hpp"

#include <QAbstractButton>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QGroupBox>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QLibraryInfo>
#include <QProcess>
#include <QPushButton>
#include <QSignalSpy>
#include <QStandardPaths>
#include <QTemporaryDir>
#include <QTranslator>

namespace {

QString encontrar_lrelease_teste() {
    QStringList candidates;
#ifdef CM_LRELEASE_EXECUTABLE
    const QString configured = QStringLiteral(CM_LRELEASE_EXECUTABLE);
    if (!configured.isEmpty()) {
        candidates << configured;
    }
#endif
    const QString qtBin = QLibraryInfo::path(QLibraryInfo::BinariesPath);
    if (!qtBin.isEmpty()) {
        candidates << (qtBin + QStringLiteral("/lrelease.exe"))
                   << (qtBin + QStringLiteral("/lrelease"));
    }
    const QString onPath = QStandardPaths::findExecutable(QStringLiteral("lrelease"));
    if (!onPath.isEmpty()) {
        candidates << onPath;
    }
    candidates << QStringLiteral("C:/Qt/6.12.0/mingw_64/bin/lrelease.exe")
               << QStringLiteral("C:/Qt/6.12.0/msvc2022_64/bin/lrelease.exe");

    for (const QString& candidate : candidates) {
        if (!candidate.isEmpty() && QFileInfo::exists(candidate) && QFileInfo(candidate).isFile()) {
            return QFileInfo(candidate).absoluteFilePath();
        }
    }
    return QString();
}

} // namespace

class TestI18nTranslations : public QObject {
    Q_OBJECT

private slots:
    void testTranslatorLifecyclePersistenceAndSignals() {
        QFile::remove(QDir(obter_caminho_persistente()).filePath("language.json"));

        GerenciadorTraducao gt;
        QCOMPARE(gt.obter_idioma_atual(), QStringLiteral("pt_BR"));
        QVERIFY(gt.idiomas_disponiveis.contains("pt_BR"));
        QVERIFY(gt.idiomas_disponiveis.contains("en_US"));
        QVERIFY(QFileInfo::exists(QDir(gt.dir_traducoes).filePath("manager_compression_en_US.qm")));
        QVERIFY(QFileInfo::exists(QDir(gt.dir_traducoes).filePath("manager_compression_pt_BR.qm")));

        // Idioma invalido nao altera estado nem emite sinal
        QSignalSpy spy(&gt, &GerenciadorTraducao::idioma_alterado);
        QVERIFY(!gt.definir_idioma("fr_FR"));
        QCOMPARE(spy.count(), 0);
        QCOMPARE(gt.obter_idioma_atual(), QStringLiteral("pt_BR"));

        // Troca para en_US e verifica traducao real de strings
        QVERIFY(gt.definir_idioma("en_US"));
        QCOMPARE(spy.count(), 1);
        QCOMPARE(spy.takeFirst().at(0).toString(), QStringLiteral("en_US"));
        QCOMPARE(gt.obter_idioma_atual(), QStringLiteral("en_US"));
        QVERIFY(gt.obter_tradutor() != nullptr);

        QCOMPARE(QCoreApplication::translate("InterfaceGrafica", "Arquivo"), QStringLiteral("File"));
        QCOMPARE(QCoreApplication::translate("InterfaceGrafica", "EXTRAÇÃO"), QStringLiteral("EXTRACTION"));
        QCOMPARE(QCoreApplication::translate("InterfaceGrafica", "Confirmar Sobrescrita"), QStringLiteral("Confirm Overwrite"));
        QCOMPARE(QCoreApplication::translate("InterfaceGrafica", "Confirmar Extração em Pasta Não Vazia"), QStringLiteral("Confirm Extraction to Non-Empty Folder"));
        QCOMPARE(QCoreApplication::translate("InterfaceGrafica", "Extração Bloqueada por Segurança"), QStringLiteral("Extraction Blocked for Security"));
        QCOMPARE(QCoreApplication::translate("InterfaceGrafica", "Aviso de Compilação de Código Aberto (AGPL-3.0-only):"), QStringLiteral("Open Source Build Notice (AGPL-3.0-only):"));
        QVERIFY(QCoreApplication::translate("InterfaceGrafica",
            "COMPRESSION MANAGER (Edição Full — uso local/pessoal) é um utilitário gráfico leve para Windows projetado para "
            "empacotamento, extração segura, confirmação de sobrescrita e verificação de integridade de arquivos e pastas. "
            "Oferece suporte a múltiplos formatos (RAR, ZIP, 7Z, TAR, WIM e outros reconhecidos pelo 7-Zip), "
            "seleção de vários diretórios de saída, métodos de compressão configuráveis, fila de processos, "
            "proteção contra travessia de diretórios e operação via arrastar-e-soltar em interface multilíngue (pt_BR / en_US).")
            .contains(QStringLiteral("Full Edition")));
        QVERIFY(QCoreApplication::translate("InterfaceGrafica",
            "COMPRESSION MANAGER (Edição Standard) é um utilitário gráfico leve e gratuito para Windows projetado para "
            "empacotamento em formatos abertos (ZIP, 7Z, TAR, WIM e extração multiformato via 7-Zip), extração segura com "
            "proteção contra travessia de caminhos, confirmação antes de sobrescrever arquivos e verificação de integridade. "
            "Conta com seleção de vários diretórios de saída, métodos de compressão configuráveis, fila de processos, "
            "arrastar-e-soltar e interface multilíngue (pt_BR / en_US) operando 100% offline.")
            .contains(QStringLiteral("Standard Edition")));
        QCOMPARE(QCoreApplication::translate("TermosAceiteDialog", "Aceitar e Continuar"), QStringLiteral("Accept and Continue"));
        QCOMPARE(QCoreApplication::translate("TermosAceiteDialog", "Recusar e Sair"), QStringLiteral("Decline and Exit"));
        QCOMPARE(QCoreApplication::translate("TermosAceiteDialog", "Licença de Uso (EULA)"), QStringLiteral("License Agreement (EULA)"));
        QCOMPARE(QCoreApplication::translate("CompressLevels", "Armazenar"), QStringLiteral("Store"));
        QCOMPARE(QCoreApplication::translate("CompressLevels", "Ultra"), QStringLiteral("Ultra"));

        // Dynamic bidirectional translation inside TermosAceiteDialog via .qm
        {
            TermosAceiteDialog termsDlg(nullptr, QStringLiteral("pt_BR"));
            QCOMPARE(termsDlg.acceptButton()->text(), QStringLiteral("Aceitar e Continuar"));
            QCOMPARE(termsDlg.declineButton()->text(), QStringLiteral("Recusar e Sair"));
            termsDlg.atualizar_idioma(QStringLiteral("en_US"));
            QCOMPARE(termsDlg.acceptButton()->text(), QStringLiteral("Accept and Continue"));
            QCOMPARE(termsDlg.declineButton()->text(), QStringLiteral("Decline and Exit"));
            termsDlg.atualizar_idioma(QStringLiteral("pt_BR"));
            QCOMPARE(termsDlg.acceptButton()->text(), QStringLiteral("Aceitar e Continuar"));
            QCOMPARE(termsDlg.declineButton()->text(), QStringLiteral("Recusar e Sair"));
        }

        // Verifica persistencia em language.json e recarga em nova instancia
        const QString cfgPath = gt.obter_caminho_configuracao();
        QVERIFY(QFileInfo::exists(cfgPath));
        {
            GerenciadorTraducao gtReloaded;
            QCOMPARE(gtReloaded.obter_idioma_atual(), QStringLiteral("en_US"));
            QVERIFY(gtReloaded.aplicar_traducao());
            QCOMPARE(QCoreApplication::translate("InterfaceGrafica", "Arquivo"), QStringLiteral("File"));
        }

        // Restaura pt_BR
        QVERIFY(gt.definir_idioma("pt_BR"));
        QCOMPARE(gt.obter_idioma_atual(), QStringLiteral("pt_BR"));
        QCOMPARE(QCoreApplication::translate("InterfaceGrafica", "Arquivo"), QStringLiteral("Arquivo"));

        // Resiliencia com JSON corrompido
        QVERIFY(cm_test::writeBytes(cfgPath, QByteArray("{corrupt_json")));
        GerenciadorTraducao gtCorrupt;
        QCOMPARE(gtCorrupt.obter_idioma_atual(), QStringLiteral("pt_BR"));
    }

    void testTranslatableDialogsAndButtons() {
        QFile::remove(QDir(obter_caminho_persistente()).filePath("language.json"));
        GerenciadorTraducao gt;

        // DialogoTraduzivel
        DialogoTraduzivel dlg;
        auto* lbl = new QLabel(&dlg);
        auto* btn = new QPushButton(&dlg);
        auto* grp = new QGroupBox(&dlg);
        dlg.adicionar_texto_traduzir(lbl, "Arquivo", "InterfaceGrafica");
        dlg.adicionar_texto_traduzir(btn, "Sair", "InterfaceGrafica");
        dlg.adicionar_texto_traduzir(grp, "Opções", "InterfaceGrafica");

        QVERIFY(gt.definir_idioma("en_US"));
        dlg.traduzir_interface();
        QCOMPARE(lbl->text(), QStringLiteral("File"));
        QCOMPARE(btn->text(), QStringLiteral("Exit"));
        QCOMPARE(grp->title(), QStringLiteral("Options"));

        // FileDialogTraduzivel
        FileDialogTraduzivel fileDlg;
        fileDlg.traduzir_botoes();
        QCOMPARE(fileDlg.labelText(QFileDialog::Accept), QCoreApplication::translate("FileDialog", "Abrir"));
        QCOMPARE(fileDlg.labelText(QFileDialog::Reject), QCoreApplication::translate("FileDialog", "Cancelar"));

        // MessageBoxTraduzivel
        MessageBoxTraduzivel msgBox(QMessageBox::Question, "Aviso", "Deseja adicionar mais diretórios?",
                                    QMessageBox::Yes | QMessageBox::No);
        msgBox.atualizar_traducao();
        QCOMPARE(msgBox.windowTitle(), QCoreApplication::translate("InterfaceGrafica", "Aviso"));
        QCOMPARE(msgBox.text(), QCoreApplication::translate("InterfaceGrafica", "Deseja adicionar mais diretórios?"));
        QVERIFY(msgBox.button(QMessageBox::Yes) != nullptr);
        QCOMPARE(msgBox.button(QMessageBox::Yes)->text(), QCoreApplication::translate("Dialog", "Sim"));
        QCOMPARE(msgBox.button(QMessageBox::No)->text(), QCoreApplication::translate("Dialog", "Não"));

        // Volta para pt_BR
        QVERIFY(gt.definir_idioma("pt_BR"));
        dlg.traduzir_interface();
        msgBox.atualizar_traducao();
        QCOMPARE(lbl->text(), QStringLiteral("Arquivo"));
        QCOMPARE(msgBox.button(QMessageBox::Yes)->text(), QStringLiteral("Sim"));
    }

    void testIsolatedLreleaseCompilationToTempDir() {
        const QString lreleaseExe = encontrar_lrelease_teste();
        QVERIFY2(!lreleaseExe.isEmpty(), "encontrar_lrelease_teste() returned empty");

        QTemporaryDir tempOut;
        QVERIFY(tempOut.isValid());

        const QString tsDir = QDir(cm_test::sourceRootDir()).filePath("source/language/translations");
        QVERIFY(QDir(tsDir).exists());

        for (const QString& lang : { "pt_BR", "en_US" }) {
            const QString tsFile = QDir(tsDir).filePath(QString("manager_compression_%1.ts").arg(lang));
            const QString qmOut = QDir(tempOut.path()).filePath(QString("manager_compression_%1.qm").arg(lang));
            QVERIFY2(QFileInfo::exists(tsFile), qPrintable("Missing .ts source: " + tsFile));

            QProcess proc;
            proc.start(lreleaseExe, { tsFile, "-qm", qmOut });
            QVERIFY2(proc.waitForStarted(5000), qPrintable("Failed to start lrelease: " + lreleaseExe));
            QVERIFY2(proc.waitForFinished(15000), "lrelease timed out");
            QCOMPARE(proc.exitCode(), 0);
            QVERIFY(QFileInfo::exists(qmOut) && QFileInfo(qmOut).size() > 0);

            QTranslator probe;
            QVERIFY2(probe.load(qmOut), qPrintable("Compiled .qm invalid: " + qmOut));
        }
    }
};

CM_TEST_MAIN(TestI18nTranslations)
#ifndef __INTELLISENSE__
#include "test_03_i18n_translations.moc"
#endif
