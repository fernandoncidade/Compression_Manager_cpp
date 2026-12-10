// SPDX-License-Identifier: AGPL-3.0-only
#include "mtcomp_02_motoresCompressao.hpp"
#include "source/GerenciamentoUI/ui_03_dragDrop.hpp"
#include "source/utils/ApplicationPathUtils.hpp"
#include "source/utils/LogManager.hpp"

#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QProcess>
#include <QTemporaryDir>

namespace {

const QStringList WINRAR_PATHS = {
    "C:\\Program Files\\WinRAR\\WinRAR.exe",
    "C:\\Program Files (x86)\\WinRAR\\WinRAR.exe",
    "C:\\Program Files\\Compression Manager\\plugins\\WinRAR\\WinRAR.exe",
    "C:\\Program Files (x86)\\Compression Manager\\plugins\\WinRAR\\WinRAR.exe",
};

const QStringList SEVENZIP_PATHS = {
    "C:\\Program Files\\7-Zip\\7zG.exe",
    "C:\\Program Files (x86)\\7-Zip\\7zG.exe",
    "C:\\Program Files\\7-Zip\\7z.exe",
    "C:\\Program Files (x86)\\7-Zip\\7z.exe",
    "C:\\Program Files\\Compression Manager\\plugins\\7Z\\7zG.exe",
    "C:\\Program Files\\Compression Manager\\plugins\\7Z\\7z.exe",
    "C:\\Program Files (x86)\\Compression Manager\\plugins\\7Z\\7zG.exe",
    "C:\\Program Files (x86)\\Compression Manager\\plugins\\7Z\\7z.exe",
};

const QStringList INSTALLED_PLUGIN_DIRS_7Z = {
    "C:\\Program Files\\Compression Manager\\plugins\\7Z",
    "C:\\Program Files (x86)\\Compression Manager\\plugins\\7Z",
    "C:\\Program Files\\Compression Manager\\plugins\\7-Zip",
    "C:\\Program Files (x86)\\Compression Manager\\plugins\\7-Zip",
};

bool runProcessArguments(const QString& program, const QStringList& arguments, int* exitCodeOut = nullptr) {
    if (program.trimmed().isEmpty()) {
        LogManager::error(QStringLiteral("Executável do motor de compressão não configurado."));
        return false;
    }
    QProcess process;
    process.start(program, arguments);
    if (!process.waitForStarted(10000)) {
        LogManager::error(QStringLiteral("Falha ao iniciar '%1': %2").arg(program, process.errorString()));
        return false;
    }
    process.waitForFinished(-1);
    if (exitCodeOut) {
        *exitCodeOut = process.exitCode();
    }
    return process.exitStatus() == QProcess::NormalExit && process.exitCode() == 0;
}

bool validar_link_destino_seguro(const QString& entryPath,
                                 const QString& linkTarget,
                                 const QString& targetOutputDir,
                                 bool relativeToEntryParent) {
    if (linkTarget.isEmpty()) {
        return true;
    }
    for (const QChar ch : linkTarget) {
        if (ch.unicode() < 0x20) {
            return false;
        }
    }

    QString normTarget = linkTarget;
    normTarget.replace(QLatin1Char('\\'), QLatin1Char('/'));
    if (normTarget.startsWith(QLatin1Char('/')) ||
        (normTarget.size() >= 2 && normTarget.at(0).isLetter() && normTarget.at(1) == QLatin1Char(':')) ||
        normTarget.contains(QLatin1Char(':'))) {
        return false;
    }

    QString combined = normTarget;
    if (relativeToEntryParent && !entryPath.isEmpty()) {
        QString normEntry = entryPath;
        normEntry.replace(QLatin1Char('\\'), QLatin1Char('/'));
        const QString parentDir = QFileInfo(normEntry).path();
        if (!parentDir.isEmpty() && parentDir != QLatin1String(".")) {
            combined = parentDir + QLatin1Char('/') + normTarget;
        }
    }

    const QString cleanedCombined = QDir::cleanPath(combined);
    return caminho_entrada_arquivo_seguro(cleanedCombined, targetOutputDir);
}

void appendUniqueEntry(QStringList& list, const QString& item) {
    if (!list.contains(item)) {
        list.append(item);
    }
}

} // namespace

QString buscar_diretorio_plugins_7z() {
    try {
        QString app_dir = QCoreApplication::applicationDirPath();
        QString app_base = get_app_base_path();

        QStringList candidatos = {
            QDir(app_dir).filePath("plugins/7Z"),
            QDir(app_dir).filePath("plugins/7-Zip"),
            QDir(app_base).filePath("plugins/7Z"),
            QDir(app_base).filePath("plugins/7-Zip"),
            "C:\\Program Files\\Compression Manager\\plugins\\7Z",
            "C:\\Program Files (x86)\\Compression Manager\\plugins\\7Z",
            "C:\\Program Files\\Compression Manager\\plugins\\7-Zip",
            "C:\\Program Files (x86)\\Compression Manager\\plugins\\7-Zip"
        };

        for (const QString& cand : candidatos) {
            if (QDir(cand).exists()) {
                return QDir(cand).absolutePath();
            }
        }

        return QString();
    } catch (const std::exception& e) {
        LogManager::error(QString("Erro ao buscar diretório de plugins 7Z: %1").arg(e.what()));
        return QString();
    }
}

QString buscar_diretorio_plugins_winrar() {
    try {
        QString app_dir = QCoreApplication::applicationDirPath();
        QString app_base = get_app_base_path();

        QStringList candidatos = {
            QDir(app_dir).filePath("plugins/WinRAR"),
            QDir(app_base).filePath("plugins/WinRAR"),
            "C:\\Program Files\\Compression Manager\\plugins\\WinRAR",
            "C:\\Program Files (x86)\\Compression Manager\\plugins\\WinRAR"
        };

        for (const QString& cand : candidatos) {
            if (QDir(cand).exists()) {
                return QDir(cand).absolutePath();
            }
        }

        return QString();
    } catch (const std::exception& e) {
        LogManager::error(QString("Erro ao buscar diretório de plugins WinRAR: %1").arg(e.what()));
        return QString();
    }
}

QString buscar_arquivo_plugin(const QString& nome_pasta, const QString& nome_arquivo) {
    try {
        QString app_dir = QCoreApplication::applicationDirPath();
        QString app_base = get_app_base_path();

        QStringList pastas_teste = { nome_pasta };
        if (nome_pasta.compare("7Z", Qt::CaseInsensitive) == 0) {
            pastas_teste << "7-Zip";
        } else if (nome_pasta.compare("7-Zip", Qt::CaseInsensitive) == 0) {
            pastas_teste << "7Z";
        }

        for (const QString& pasta : pastas_teste) {
            QString sub = QString("plugins/%1/%2").arg(pasta, nome_arquivo);

            QString local_path = QDir(app_dir).filePath(sub);
            if (QFileInfo::exists(local_path)) {
                return QFileInfo(local_path).absoluteFilePath();
            }

            QString base_path = QDir(app_base).filePath(sub);
            if (QFileInfo::exists(base_path)) {
                return QFileInfo(base_path).absoluteFilePath();
            }

            QString prog_path = QString("C:\\Program Files\\Compression Manager\\plugins\\%1\\%2").arg(pasta, nome_arquivo);
            if (QFileInfo::exists(prog_path)) {
                return QFileInfo(prog_path).absoluteFilePath();
            }

            QString prog86_path = QString("C:\\Program Files (x86)\\Compression Manager\\plugins\\%1\\%2").arg(pasta, nome_arquivo);
            if (QFileInfo::exists(prog86_path)) {
                return QFileInfo(prog86_path).absoluteFilePath();
            }
        }

        return QString();
    } catch (const std::exception& e) {
        LogManager::error(QString("Erro ao buscar arquivo de plugin '%1/%2': %3").arg(nome_pasta, nome_arquivo, e.what()));
        return QString();
    }
}

QString buscar_executavel(const QString& nome_pasta, const QString& nome_executavel, const QStringList& possiveis_caminhos) {
    try {
        // 1. Prioridade: verificar se existe nos caminhos externos do sistema
        for (const QString& caminho : possiveis_caminhos) {
            if (QFileInfo::exists(caminho)) {
                LogManager::info(QString("Executável '%1' encontrado no caminho externo do sistema: %2").arg(nome_executavel, caminho));
                return QFileInfo(caminho).absoluteFilePath();
            }
        }

        // 2. Quando não encontrar no sistema, buscar nos diretórios de plugins (ex: plugins/WinRAR, plugins/7Z)
        QString app_dir = QCoreApplication::applicationDirPath();
        QString app_base_path = get_app_base_path();

        QString sub = QString("plugins/%1").arg(nome_pasta);

        QString local_path = QDir(app_dir).filePath(QString("%1/%2").arg(sub, nome_executavel));
        if (QFileInfo::exists(local_path)) {
            LogManager::info(QString("Executável '%1' encontrado no diretório de plugins copiado: %2").arg(nome_executavel, local_path));
            return QFileInfo(local_path).absoluteFilePath();
        }

        QString bundle_path = QDir(app_base_path).filePath(QString("%1/%2").arg(sub, nome_executavel));
        if (QFileInfo::exists(bundle_path)) {
            LogManager::info(QString("Executável '%1' encontrado no diretório base de plugins: %2").arg(nome_executavel, bundle_path));
            return QFileInfo(bundle_path).absoluteFilePath();
        }

        // 3. Buscar nos diretórios de instalação do Compression Manager (Inno Setup)
        QStringList instalados = {
            QString("C:\\Program Files\\Compression Manager\\plugins\\%1\\%2").arg(nome_pasta, nome_executavel),
            QString("C:\\Program Files (x86)\\Compression Manager\\plugins\\%1\\%2").arg(nome_pasta, nome_executavel)
        };

        for (const QString& inst : instalados) {
            if (QFileInfo::exists(inst)) {
                LogManager::info(QString("Executável '%1' encontrado no diretório de instalação do Compression Manager: %2").arg(nome_executavel, inst));
                return QFileInfo(inst).absoluteFilePath();
            }
        }

        return QString();
    } catch (const std::exception& e) {
        LogManager::error(QString("Erro ao buscar executável '%1': %2").arg(nome_executavel, e.what()));
        return QString();
    }
}

QString buscar_winrar_executavel() {
#if !ENABLE_RAR_SUPPORT
    return QString();
#else
    try {
        // 1. Verificar caminhos externos padrão no sistema e na pasta de instalação do Compression Manager
        for (const QString& caminho : WINRAR_PATHS) {
            if (QFileInfo::exists(caminho)) {
                LogManager::info(QString("WinRAR encontrado no caminho do sistema / instalação: %1").arg(caminho));
                return QFileInfo(caminho).absoluteFilePath();
            }
        }

        // 2. Fallback: quando não instalado no sistema, buscar nos diretórios de plugins locais e instalados
        QString app_dir = QCoreApplication::applicationDirPath();
        QString app_base = get_app_base_path();

        QStringList pastas_candidatas = {
            QDir(app_dir).filePath("plugins/WinRAR/WinRAR.exe"),
            QDir(app_base).filePath("plugins/WinRAR/WinRAR.exe"),
            "C:\\Program Files\\Compression Manager\\plugins\\WinRAR\\WinRAR.exe",
            "C:\\Program Files (x86)\\Compression Manager\\plugins\\WinRAR\\WinRAR.exe"
        };

        for (const QString& candidato : pastas_candidatas) {
            if (QFileInfo::exists(candidato)) {
                LogManager::info(QString("WinRAR encontrado no diretório de plugins: %1").arg(candidato));
                return QFileInfo(candidato).absoluteFilePath();
            }
        }

        return QString();
    } catch (const std::exception& e) {
        LogManager::error(QString("Erro ao buscar executável WinRAR: %1").arg(e.what()));
        return QString();
    }
#endif
}

QString buscar_sevenzip_executavel() {
    try {
        // 1. Verificar caminhos externos padrão no sistema e na pasta de instalação do Compression Manager
        for (const QString& caminho : SEVENZIP_PATHS) {
            if (QFileInfo::exists(caminho)) {
                LogManager::info(QString("7-Zip encontrado no caminho do sistema / instalação: %1").arg(caminho));
                return QFileInfo(caminho).absoluteFilePath();
            }
        }

        // 2. Fallback: quando não instalado no sistema, buscar nos diretórios de plugins locais e instalados
        QString app_dir = QCoreApplication::applicationDirPath();
        QString app_base = get_app_base_path();

        QStringList subpastas = {
            "plugins/7Z",
            "plugins/7-Zip"
        };

        QStringList executaveis = {
            "7zG.exe",
            "7z.exe"
        };

        for (const QString& sub : subpastas) {
            for (const QString& exe : executaveis) {
                QString local_path = QDir(app_dir).filePath(QString("%1/%2").arg(sub, exe));
                if (QFileInfo::exists(local_path)) {
                    LogManager::info(QString("7-Zip encontrado no diretório de plugins: %1").arg(local_path));
                    return QFileInfo(local_path).absoluteFilePath();
                }

                QString base_path = QDir(app_base).filePath(QString("%1/%2").arg(sub, exe));
                if (QFileInfo::exists(base_path)) {
                    LogManager::info(QString("7-Zip encontrado no diretório base de plugins: %1").arg(base_path));
                    return QFileInfo(base_path).absoluteFilePath();
                }
            }
        }

        for (const QString& dir_instalado : INSTALLED_PLUGIN_DIRS_7Z) {
            for (const QString& exe : executaveis) {
                QString inst_path = QDir(dir_instalado).filePath(exe);
                if (QFileInfo::exists(inst_path)) {
                    LogManager::info(QString("7-Zip encontrado no diretório de plugins da instalação: %1").arg(inst_path));
                    return QFileInfo(inst_path).absoluteFilePath();
                }
            }
        }

        return QString();
    } catch (const std::exception& e) {
        LogManager::error(QString("Erro ao buscar executável 7-Zip: %1").arg(e.what()));
        return QString();
    }
}

bool caminho_entrada_arquivo_seguro(const QString& entryPath, const QString& targetOutputDir) {
    if (entryPath.isEmpty() || targetOutputDir.trimmed().isEmpty()) {
        return false;
    }

    for (const QChar ch : entryPath) {
        if (ch.unicode() < 0x20) {
            return false;
        }
    }

    QString norm = entryPath;
    norm.replace(QLatin1Char('\\'), QLatin1Char('/'));

    if (norm.startsWith(QLatin1Char('/'))) {
        return false;
    }
    if (norm.size() >= 2 && norm.at(0).isLetter() && norm.at(1) == QLatin1Char(':')) {
        return false;
    }

    const QStringList segments = norm.split(QLatin1Char('/'), Qt::SkipEmptyParts);
    for (const QString& seg : segments) {
        if (seg == QLatin1String("..") || seg.contains(QLatin1Char(':'))) {
            return false;
        }
    }

    const QString cleanBase = QDir::cleanPath(QDir(targetOutputDir).absolutePath());
    const QString resolvedTarget = QDir::cleanPath(QDir(cleanBase).filePath(norm));
    const QString baseWithSlash = cleanBase.endsWith(QLatin1Char('/'))
        ? cleanBase
        : (cleanBase + QLatin1Char('/'));

    if (resolvedTarget.compare(cleanBase, Qt::CaseInsensitive) != 0 &&
        !resolvedTarget.startsWith(baseWithSlash, Qt::CaseInsensitive)) {
        return false;
    }

    return true;
}

QString resolver_sevenzip_console(const QString& sevenzip_executable) {
    if (!sevenzip_executable.trimmed().isEmpty()) {
        const QFileInfo fi(sevenzip_executable);
        if (fi.fileName().compare(QStringLiteral("7z.exe"), Qt::CaseInsensitive) == 0 &&
            fi.exists() && fi.isFile()) {
            return fi.absoluteFilePath();
        }
        const QString sibling = fi.absoluteDir().filePath(QStringLiteral("7z.exe"));
        if (QFileInfo::exists(sibling) && QFileInfo(sibling).isFile()) {
            return QFileInfo(sibling).absoluteFilePath();
        }
    }

    const QString pluginConsole = buscar_arquivo_plugin(QStringLiteral("7Z"), QStringLiteral("7z.exe"));
    if (!pluginConsole.isEmpty() && QFileInfo::exists(pluginConsole)) {
        return pluginConsole;
    }

    for (const QString& candidate : {
        QStringLiteral("C:\\Program Files\\7-Zip\\7z.exe"),
        QStringLiteral("C:\\Program Files (x86)\\7-Zip\\7z.exe"),
        QStringLiteral("C:\\Program Files\\Compression Manager\\plugins\\7Z\\7z.exe"),
        QStringLiteral("C:\\Program Files (x86)\\Compression Manager\\plugins\\7Z\\7z.exe")
    }) {
        if (QFileInfo::exists(candidate) && QFileInfo(candidate).isFile()) {
            return QFileInfo(candidate).absoluteFilePath();
        }
    }

    return QString();
}

ArchiveSafetyReport validar_seguranca_arquivo_compactado(const QString& sevenzip_executable,
                                                         const QString& archive_path,
                                                         const QString& output_path) {
    ArchiveSafetyReport report;

    if (!QFileInfo::exists(archive_path) || !QFileInfo(archive_path).isFile()) {
        report.safe = false;
        report.errorDetail = QStringLiteral("Arquivo compactado não encontrado: %1").arg(archive_path);
        return report;
    }

    const QString consoleExe = resolver_sevenzip_console(sevenzip_executable);
    if (consoleExe.isEmpty()) {
        report.safe = false;
        report.errorDetail = QStringLiteral("Executável de console 7z.exe indisponível para inspeção de segurança.");
        return report;
    }

    QProcess proc;
    proc.start(consoleExe, { QStringLiteral("l"), QStringLiteral("-slt"), archive_path });
    if (!proc.waitForStarted(10000)) {
        report.safe = false;
        report.errorDetail = QStringLiteral("Falha ao iniciar inspeção 7z.exe: %1").arg(proc.errorString());
        return report;
    }
    proc.waitForFinished(-1);

    if (proc.exitStatus() != QProcess::NormalExit || proc.exitCode() != 0) {
        report.safe = false;
        report.errorDetail = QStringLiteral("Falha ao listar conteúdo de '%1' (código %2).")
                                 .arg(archive_path)
                                 .arg(proc.exitCode());
        return report;
    }

    // Só analisa entradas após o separador "----------", pois o cabeçalho anterior exibe o Path absoluto do próprio arquivo.
    const QString output = QString::fromUtf8(proc.readAllStandardOutput());
    const QStringList lines = output.split(QLatin1Char('\n'));

    bool inEntries = false;
    QString currentEntryPath;

    for (QString line : lines) {
        if (line.endsWith(QLatin1Char('\r'))) {
            line.chop(1);
        }

        if (!inEntries) {
            if (line.trimmed() == QLatin1String("----------")) {
                inEntries = true;
            }
            continue;
        }

        if (line.trimmed().isEmpty()) {
            currentEntryPath.clear();
            continue;
        }

        if (line.startsWith(QLatin1String("Path = "))) {
            currentEntryPath = line.mid(7);
            if (!currentEntryPath.isEmpty() && !caminho_entrada_arquivo_seguro(currentEntryPath, output_path)) {
                appendUniqueEntry(report.unsafeEntries, currentEntryPath);
            }
        } else if (line.startsWith(QLatin1String("Symbolic Link = ")) || line.startsWith(QLatin1String("Link = "))) {
            const int eqIdx = line.indexOf(QLatin1String(" = "));
            const QString target = (eqIdx >= 0) ? line.mid(eqIdx + 3) : QString();
            if (!target.isEmpty() && !validar_link_destino_seguro(currentEntryPath, target, output_path, true)) {
                const QString label = currentEntryPath.isEmpty()
                    ? target
                    : QStringLiteral("%1 -> %2").arg(currentEntryPath, target);
                appendUniqueEntry(report.unsafeEntries, label);
            }
        } else if (line.startsWith(QLatin1String("Hard Link = "))) {
            const QString target = line.mid(12);
            if (!target.isEmpty() && !validar_link_destino_seguro(currentEntryPath, target, output_path, false)) {
                const QString label = currentEntryPath.isEmpty()
                    ? target
                    : QStringLiteral("%1 -> %2").arg(currentEntryPath, target);
                appendUniqueEntry(report.unsafeEntries, label);
            }
        }
    }

    report.safe = report.unsafeEntries.isEmpty();
    return report;
}

CompressaoBase::CompressaoBase(const QString& executable,
                               bool update_existing,
                               DragDropListWidget* output_listbox,
                               DragDropListWidget* folder_listbox,
                               bool compress_as,
                               const QString& compression_method,
                               QObject* parent)
    : QThread(parent),
      executable(executable),
      update_existing(update_existing),
      output_listbox(output_listbox),
      folder_listbox(folder_listbox),
      compress_as(compress_as),
      compression_method(compression_method)
{
}

void CompressaoBase::run() {
    try {
        if (!output_listbox || !folder_listbox) {
            emit finished();
            return;
        }

        QStringList output_paths;
        for (int i = 0; i < output_listbox->count(); ++i) {
            output_paths << output_listbox->item(i)->text();
        }

        if (output_paths.isEmpty()) {
            emit finished();
            return;
        }

        for (int idx = 0; idx < folder_listbox->count(); ++idx) {
            QString folder_path = folder_listbox->item(idx)->text();
            QFileInfo fi(folder_path);
            QString folder_name = fi.fileName();
            if (folder_name.isEmpty()) {
                folder_name = fi.dir().dirName();
            }

            for (const QString& output_path : output_paths) {
                comprimir(output_path, folder_path, folder_name);
            }
        }
    } catch (const std::exception& e) {
        LogManager::error(QString("Erro no método run de CompressaoBase: %1").arg(e.what()));
    }
    emit finished();
}

CompressaoRAR::CompressaoRAR(const QString& executable,
                             bool update_existing,
                             DragDropListWidget* output_listbox,
                             DragDropListWidget* folder_listbox,
                             bool compress_as,
                             const QString& compression_method,
                             QObject* parent)
    : CompressaoBase(executable, update_existing, output_listbox, folder_listbox, compress_as, compression_method, parent)
{
    format = "rar";
}

void CompressaoRAR::comprimir(const QString& output_path, const QString& folder_path, const QString& folder_name) {
    try {
        const QString compressed_file = QDir(output_path).filePath(QString("%1.rar").arg(folder_name));
        const QString op = update_existing ? QStringLiteral("u") : QStringLiteral("a");
        QStringList args = { op, QStringLiteral("-r") };
        if (compression_method != QLatin1String("0") && !compression_method.isEmpty()) {
            args << QStringLiteral("-s");
        }
        args << QStringLiteral("-ep1")
             << (QStringLiteral("-m") + compression_method)
             << QStringLiteral("-afrar")
             << compressed_file
             << folder_path;

        runProcessArguments(executable, args);
    } catch (const std::exception& e) {
        LogManager::error(QString("Erro ao comprimir (RAR) pasta '%1' em '%2': %3").arg(folder_path, output_path, e.what()));
    }
}

CompressaoZIP::CompressaoZIP(const QString& executable,
                             bool update_existing,
                             DragDropListWidget* output_listbox,
                             DragDropListWidget* folder_listbox,
                             bool compress_as,
                             const QString& compression_method,
                             QObject* parent)
    : CompressaoBase(executable, update_existing, output_listbox, folder_listbox, compress_as, compression_method, parent)
{
    format = "zip";
}

void CompressaoZIP::comprimir(const QString& output_path, const QString& folder_path, const QString& folder_name) {
    try {
        const QString compressed_file = QDir(output_path).filePath(QString("%1.zip").arg(folder_name));
        const QString op = update_existing ? QStringLiteral("u") : QStringLiteral("a");
        const QStringList args = {
            op,
            QStringLiteral("-r"),
            QStringLiteral("-tzip"),
            QStringLiteral("-mx=") + compression_method,
            compressed_file,
            folder_path
        };

        runProcessArguments(executable, args);
    } catch (const std::exception& e) {
        LogManager::error(QString("Erro ao comprimir (ZIP) pasta '%1' em '%2': %3").arg(folder_path, output_path, e.what()));
    }
}

Compressao7Z::Compressao7Z(const QString& executable,
                           bool update_existing,
                           DragDropListWidget* output_listbox,
                           DragDropListWidget* folder_listbox,
                           bool compress_as,
                           const QString& compression_method,
                           QObject* parent)
    : CompressaoBase(executable, update_existing, output_listbox, folder_listbox, compress_as, compression_method, parent)
{
    format = "7z";
}

void Compressao7Z::comprimir(const QString& output_path, const QString& folder_path, const QString& folder_name) {
    try {
        const QString compressed_file = QDir(output_path).filePath(QString("%1.7z").arg(folder_name));
        const QString op = update_existing ? QStringLiteral("u") : QStringLiteral("a");
        const QStringList args = {
            op,
            QStringLiteral("-r"),
            QStringLiteral("-t7z"),
            QStringLiteral("-mx=") + compression_method,
            compressed_file,
            folder_path
        };

        runProcessArguments(executable, args);
    } catch (const std::exception& e) {
        LogManager::error(QString("Erro ao comprimir (7Z) pasta '%1' em '%2': %3").arg(folder_path, output_path, e.what()));
    }
}

CompressaoTAR::CompressaoTAR(const QString& executable,
                             bool update_existing,
                             DragDropListWidget* output_listbox,
                             DragDropListWidget* folder_listbox,
                             bool compress_as,
                             const QString& compression_method,
                             QObject* parent)
    : CompressaoBase(executable, update_existing, output_listbox, folder_listbox, compress_as, compression_method, parent)
{
    format = "tar";
}

void CompressaoTAR::comprimir(const QString& output_path, const QString& folder_path, const QString& folder_name) {
    try {
        const QString compressed_file = QDir(output_path).filePath(QString("%1.tar").arg(folder_name));
        const QString op = update_existing ? QStringLiteral("u") : QStringLiteral("a");
        const QStringList args = {
            op,
            QStringLiteral("-r"),
            QStringLiteral("-ttar"),
            compressed_file,
            folder_path
        };

        runProcessArguments(executable, args);
    } catch (const std::exception& e) {
        LogManager::error(QString("Erro ao comprimir (TAR) pasta '%1' em '%2': %3").arg(folder_path, output_path, e.what()));
    }
}

CompressaoWIM::CompressaoWIM(const QString& executable,
                             bool update_existing,
                             DragDropListWidget* output_listbox,
                             DragDropListWidget* folder_listbox,
                             bool compress_as,
                             const QString& compression_method,
                             QObject* parent)
    : CompressaoBase(executable, update_existing, output_listbox, folder_listbox, compress_as, compression_method, parent)
{
    format = "wim";
}

void CompressaoWIM::comprimir(const QString& output_path, const QString& folder_path, const QString& folder_name) {
    try {
        const QString compressed_file = QDir(output_path).filePath(QString("%1.wim").arg(folder_name));
        const QString op = update_existing ? QStringLiteral("u") : QStringLiteral("a");
        const QStringList args = {
            op,
            QStringLiteral("-r"),
            QStringLiteral("-twim"),
            compressed_file,
            folder_path
        };

        runProcessArguments(executable, args);
    } catch (const std::exception& e) {
        LogManager::error(QString("Erro ao comprimir (WIM) pasta '%1' em '%2': %3").arg(folder_path, output_path, e.what()));
    }
}

TesteIntegridade::TesteIntegridade(const QString& sevenzip_executable, const QStringList& compressed_files, QObject* parent)
    : QThread(parent),
      sevenzip_executable(sevenzip_executable),
      compressed_files(compressed_files)
{
}

void TesteIntegridade::run() {
    try {
        const QStringList supportedExts = {
            ".rar", ".zip", ".7z", ".bz2", ".tar", ".wim", ".tar.xz", ".zipx", ".tgz", ".tar.gz", ".lzh", ".iso"
        };

        for (const QString& compressed_file : compressed_files) {
            QString lower = compressed_file.toLower();
            bool matches = false;
            for (const QString& ext : supportedExts) {
                if (lower.endsWith(ext)) {
                    matches = true;
                    break;
                }
            }

            if (matches) {
                int exitCode = -1;
                const bool ok = runProcessArguments(
                    sevenzip_executable,
                    { QStringLiteral("t"), compressed_file },
                    &exitCode
                );
                if (!ok || exitCode != 0) {
                    LogManager::error("Falha na verificação de integridade do arquivo: " + compressed_file);
                }
            }
        }
    } catch (const std::exception& e) {
        LogManager::error(QString("Erro no método run de TesteIntegridade: %1").arg(e.what()));
    }
    emit finished();
}

Extracao::Extracao(const QString& sevenzip_executable,
                   DragDropListWidget* output_listbox,
                   DragDropListWidget* folder_listbox,
                   QObject* parent)
    : QThread(parent),
      sevenzip_executable(sevenzip_executable),
      output_listbox(output_listbox),
      folder_listbox(folder_listbox)
{
}

void Extracao::run() {
    blocked_archives.clear();
    try {
        if (!output_listbox || !folder_listbox) {
            emit finished();
            return;
        }

        QStringList output_paths;
        for (int idx = 0; idx < output_listbox->count(); ++idx) {
            output_paths << output_listbox->item(idx)->text();
        }

        if (output_paths.isEmpty()) {
            emit finished();
            return;
        }

        for (int idx = 0; idx < folder_listbox->count(); ++idx) {
            QString archive_path = folder_listbox->item(idx)->text();
            for (const QString& output_path : output_paths) {
                extrair(archive_path, output_path);
            }
        }
    } catch (const std::exception& e) {
        LogManager::error(QString("Erro no método run de Extracao: %1").arg(e.what()));
    }
    emit finished();
}

bool Extracao::runSafeExtraction(const QString& archivePath, const QString& destDir) {
    const ArchiveSafetyReport report = validar_seguranca_arquivo_compactado(
        sevenzip_executable,
        archivePath,
        destDir
    );
    if (!report.safe) {
        const QString detail = !report.unsafeEntries.isEmpty()
            ? report.unsafeEntries.join(QStringLiteral(", "))
            : report.errorDetail;
        LogManager::error(
            QStringLiteral("Extração bloqueada por segurança (travessia de caminho / arquivo inválido) em '%1': %2")
                .arg(archivePath, detail)
        );
        if (!blocked_archives.contains(archivePath)) {
            blocked_archives.append(archivePath);
        }
        emit securityBlocked(archivePath, report.unsafeEntries);
        return false;
    }

    const QStringList args = {
        QStringLiteral("x"),
        QStringLiteral("-y"),
        archivePath,
        QStringLiteral("-o") + destDir
    };
    return runProcessArguments(sevenzip_executable, args);
}

void Extracao::extrair(const QString& archive_path, const QString& output_path) {
    try {
        QString lower = archive_path.toLower();

        if (lower.endsWith(".rar") || lower.endsWith(".zip") || lower.endsWith(".7z") ||
            lower.endsWith(".tar") || lower.endsWith(".wim") ||
            lower.endsWith(".zipx") || lower.endsWith(".lzh") || lower.endsWith(".iso")) {
            runSafeExtraction(archive_path, output_path);
        } else if (lower.endsWith(".bz2")) {
            QTemporaryDir tempDir;
            if (tempDir.isValid()) {
                QFileInfo fi(archive_path);
                QString base = fi.fileName();
                base.remove(".bz2", Qt::CaseInsensitive);
                QString tempTar = QDir(tempDir.path()).filePath(base);

                if (!runSafeExtraction(archive_path, tempDir.path())) {
                    return;
                }
                if (QFileInfo::exists(tempTar)) {
                    runSafeExtraction(tempTar, output_path);
                }
            }
        } else if (lower.endsWith(".tar.xz") || lower.endsWith(".tgz") || lower.endsWith(".tar.gz")) {
            QTemporaryDir tempDir;
            if (tempDir.isValid()) {
                QFileInfo fi(archive_path);
                QString base = fi.fileName();
                base.replace(".xz", "", Qt::CaseInsensitive);
                base.replace(".tgz", ".tar", Qt::CaseInsensitive);
                base.replace(".gz", "", Qt::CaseInsensitive);
                QString tempTar = QDir(tempDir.path()).filePath(base);

                if (!runSafeExtraction(archive_path, tempDir.path())) {
                    return;
                }
                if (QFileInfo::exists(tempTar)) {
                    runSafeExtraction(tempTar, output_path);
                }
            }
        }
    } catch (const std::exception& e) {
        LogManager::error(QString("Erro no método extrair de Extracao: %1").arg(e.what()));
    }
}
