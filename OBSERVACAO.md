# OBSERVAÇÃO TÉCNICA — Estado atual do projeto

Versão documentada: `2026.12.1.0`
Data do snapshot técnico: `1 de dezembro de 2026`
Repositório: `Compression_Manager_cpp`

---

## 1. Escopo e Propósito deste Documento

Este documento consolida o estado técnico, arquitetural e de distribuição do projeto **Compression_Manager_cpp** após a modernização para **C++23** nativo com **Qt 6.12.0 Widgets**, evolução a partir da base original em Python/PySide6 e do port inicial em C++17.

O documento detalha:
- A segregação rigorosa entre a **Edição Full** (`ENABLE_RAR_SUPPORT=ON`) e a **Edição Standard** (`ENABLE_RAR_SUPPORT=OFF`).
- Os fluxos unificados de compilação em **C++23 / Qt 6.12.0** via **MSVC puro x64 (`14.52.37025` / Visual Studio 18 2026 MSBuild / Windows SDK `10.0.28000.0`)** e **MinGW-w64 x64 (`GCC 15.1.0` / Ninja)** com CMake `3.28+`.
- A geração de distribuições externas ultralimpas em `D:\MISCELANEAS\VSCode\Compression_Manager` sem `vc_redist.x64.exe`, sem `rarreg.key`, sem banners promocionais da Store e sem módulos Qt não utilizados.
- Os instaladores balanceados do **Inno Setup 7** (com MSVC menor que MinGW devido ao CRT *app-local*).
- O modelo **Assimétrico/Híbrido** (`GNU AGPL-3.0-only` + `EULA Oficial / CLC` + separação de sinais distintivos e ativos institucionais), o ecossistema `.github/`, a documentação técnica em `docs/` e a árvore real atualizada do projeto.

---

## 2. Segregação Estrita de Produtos: Full vs. Standard

A compilação condicional controlada pela opção `ENABLE_RAR_SUPPORT` (`CMakeLists.txt:18-24`) produz duas edições isoladas:

### 2.1. Produto Full (`ENABLE_RAR_SUPPORT=1`)
- **Escopo:** Uso estritamente pessoal ou compilação local por usuários que já possuam instalação e licença própria do WinRAR (nunca publicado na Store e nunca distribuindo `rarreg.key`). Empacotamento em **RAR** (via `WinRAR.exe`), **ZIP**, **7Z**, **TAR** e **WIM** (via `7zG.exe` / `7z.exe`), além de extração multiformato (`.rar`, `.zip`, `.7z`, `.tar`, `.wim`, `.bz2`, `.tar.xz`, `.tgz`, `.tar.gz`, `.zipx`, `.lzh`, `.iso`).
- **Deploy Enxuto:** Copia `plugins/7Z/{7zG.exe, 7z.exe, 7z.dll, License.txt}` e `plugins/WinRAR/{WinRAR.exe, License.txt}` (`copy_lean_compression_engines.cmake`), além do ícone genérico próprio `winrar3.png` (`copy_lean_app_assets.cmake`). Bloqueia explicitamente `rarreg.key`.
- **Distribuições & Instaladores:** `Compression_Manager_Full_{mingw,msvc}` e `Compression_Manager_Full_{mingw,msvc}_v2026.11.22.0.exe`.

### 2.2. Produto Standard (`ENABLE_RAR_SUPPORT=0`)
- **Escopo:** Edição oficial gratuita para Microsoft Store e distribuição geral, focada exclusivamente em formatos abertos (**ZIP**, **7Z**, **TAR**, **WIM**) utilizando apenas o motor **7-Zip**.
- **Isolamento em Tempo de Compilação e Deploy:** `buscar_winrar_executavel()` retorna vazio (`#if !ENABLE_RAR_SUPPORT`), menus/checkboxes/manual/sobre omitem RAR e WinRAR, e tanto o deploy CMake quanto `gerar_distribuicoes_limpas.ps1` e os scripts `.iss` impedem com `#error` qualquer presença de `WinRAR.exe` ou `winrar3.png`.
- **Distribuições & Instaladores:** `Compression_Manager_Standard_{mingw,msvc}` e `Compression_Manager_Standard_{mingw,msvc}_v2026.11.22.0.exe`.

---

## 3. Diretórios de Build e Distribuição Externa Ultralimpa

### 3.1. Diretórios de Build Internos (`build/`)
```text
Compression_Manager_cpp\build\
├── build_Compression_Manager_Full_mingw/
├── build_Compression_Manager_Full_msvc/
├── build_Compression_Manager_Standard_mingw/
├── build_Compression_Manager_Standard_msvc/
├── build_suite_mingw/
└── build_suite_msvc/
```

### 3.2. Distribuições Externas Enxutas (`D:\MISCELANEAS\VSCode\Compression_Manager`) & Instaladores Inno Setup 7
*(Valores reais verificados após remoção de `vc_redist.x64.exe`, `rarreg.key`, banners da Microsoft Store, `.pdf` e módulos Qt supérfluos, já com `source/assets/` sincronizados)*:

| Pasta de Distribuição | Produto | Toolchain (C++23 / Qt 6.12.0) | Arquivos | Tamanho Descompactado | Instalador Inno Setup 7 |
|---|---|---|---:|---:|---:|
| `Compression_Manager_Full_msvc` | Full (com RAR) | MSVC `14.52.37025` / SDK `10.0.28000.0` (CRT app-local) | `58` | `35,20 MB` | `13,05 MB` |
| `Compression_Manager_Full_mingw` | Full (com RAR) | MinGW-w64 GCC `15.1.0` | `56` | `41,96 MB` | `15,13 MB` |
| `Compression_Manager_Standard_msvc` | Standard (sem RAR) | MSVC `14.52.37025` / SDK `10.0.28000.0` (CRT app-local) | `55` | `31,96 MB` | `11,57 MB` |
| `Compression_Manager_Standard_mingw` | Standard (sem RAR) | MinGW-w64 GCC `15.1.0` | `53` | `38,72 MB` | `13,63 MB` |

---

## 4. Eliminação de `vc_redist.x64.exe` e Otimização MSVC vs. MinGW

1. **Implantação CRT App-Local sem `vc_redist.x64.exe`:** A inclusão de `vc_redist.x64.exe` (~18 MB pré-comprimidos) tornava o instalador MSVC artificialmente maior que o MinGW. Os scripts `cmake/copy_msvc_runtime.cmake` e `cmake/remove_compiler_runtime_installer.cmake` copiam localmente apenas as 5 DLLs da `Microsoft.VC145.CRT` (`msvcp140.dll`, `msvcp140_1.dll`, `msvcp140_2.dll`, `vcruntime140.dll`, `vcruntime140_1.dll`) e bloqueiam `vc_redist*.exe` via `#error` nos três `.iss`, deixando os instaladores MSVC menores do que os equivalentes MinGW.
2. **Poda Estrita de Qt 6.12.0:** Apenas `Qt6Core.dll`, `Qt6Gui.dll`, `Qt6Widgets.dll` e os plugins `platforms/qwindows.dll`, `styles/qmodernwindowsstyle.dll` e `imageformats/qico.dll` são mantidos (`prune_optional_root_runtime_dlls.cmake`, `deploy_optional_qt_binary.cmake`), descartando `Qt6Network`, `Qt6Pdf`, `Qt6Svg`, `Qt6PrintSupport`, `d3dcompiler_*`, `opengl32sw.dll` e plugins não usados.
3. **Sobrescrita Explícita das DLLs GCC `15.1.0` no MinGW e Stripping (`-s`):** O `CMakeLists.txt` e o `CMakePresets.json` priorizam `C:\Qt\Tools\mingw1510_64\bin` e sobrescrevem `libgcc_s_seh-1.dll`, `libstdc++-6.dll` e `libwinpthread-1.dll` após o `windeployqt` para impedir regressão às DLLs mais antigas distribuídas dentro de `C:\Qt\6.12.0\mingw_64\bin`.

---

## 5. Suíte de Testes, Traduções e Controle de Versão

- **Compilação de Traduções (`lrelease.exe`):** Catálogos `.ts` → `.qm` em `source/language/translations/` compilados com `C:\Qt\6.12.0\msvc2022_64\bin\lrelease.exe` e validados por `test_03_i18n_translations`.
- **Suíte Completa de Testes em `tests/` (`Qt6::Test` + `CTest`):** 10 executáveis (`test_01_framework_plugins_env` a `test_10_repo_integrity_hygiene`) integrados a `build/build_suite_msvc` (MSVC puro) e `build/build_suite_mingw` (MinGW), validando plugins, traduções, licenciamento/clickwrap, persistência, UIPI Drag & Drop, empacotamento E2E (SHA-256), proteção anti-Zip Slip e sobrescrita, edições Full/Standard e higiene do repositório (`10/10` aprovados em ambas as toolchains, sem gerar distribuição externa). O arquivo legado `teste.cpp` na raiz permanece vazio (`0 bytes`) apenas para compatibilidade retroativa. *(O antigo diretório auxiliar `mocks/` e `copy_lean_mock_icons.cmake` foram removidos do projeto.)*

---

## 6. Estabilidade do Layout Duplo, MSVC Puro e Duplo Licenciamento (Versão `2026.12.1.0`)

1. **Layout Duplo e Janela Maximizada (`ginter_21_toggle_segundo_layout.cpp`, `ginter_27_adapt_layout_orientation.cpp`):** Alternância estável preservando `isMaximized()`, duas instâncias independentes de `GerenciadorInterface`, adaptação dinâmica retrato/paisagem (`win_h > 1.5 * win_w`) e equalização geométrica da coluna de botões (`LayoutsCompressao`).
2. **MSVC Puro & Organização do VS Code (`.vscode/tasks.json`):** Compilações MSVC executadas exclusivamente via `Visual Studio 18 2026` (MSBuild, sem Ninja); painel de tarefas simplificado para as 6 tarefas principais ordenadas (`CM-FULL`, `CM-STANDARD` e `SUITE` em MinGW e MSVC) com todas as subtarefas ocultadas (`"hide": true`).
3. **Modelo Assimétrico/Híbrido, Segurança e Conformidade:** Adoção estrita de **GNU `AGPL-3.0-only`** (`LICENSE` e cabeçalhos SPDX) para o código original C++23/Qt 6.12.0 e **EULA Oficial + CLC** (substituindo o SALT da Microsoft Store e explicitando a Seção 4 da LGPLv3 para o Qt 6.12.0 e a oferta escrita de 3 anos para LGPL v2.1+ do 7-Zip 26.06), separação de sinais distintivos/ativos institucionais (`source/assets/COPYRIGHT/AVISO DE COPYRIGHT E SINAL DISTINTIVO_*.txt`), ícones genéricos próprios (`winzip4.png`, `sevenzip3.png`, `winrar3.png`), modal clickwrap inicial (`ui_10_TermosAceiteDialog.cpp`), execução direta sem shell via `QProcess::start`, validação anti-Zip Slip e confirmações de sobrescrita.

---

## 7. Estrutura Atualizada do Repositório

**Root Path:** `Compression_Manager_cpp`

```
SECURITY.md
README.md
OBSERVACAO.md
MANUAL.md
main.cpp
LICENSE
CONTRIBUTING.md
CODE_OF_CONDUCT.md
CMakeLists.txt
.gitignore
.gitattributes
```

**Root Path:** `Compression_Manager_cpp\source`

```
├── 📁 GerenciamentoUI
│   ├── ⚡ ui_01_layoutsCompressao.cpp
│   ├── ⚡ ui_01_layoutsCompressao.hpp
│   ├── ⚡ ui_02_gerenteGUILayouts.cpp
│   ├── ⚡ ui_02_gerenteGUILayouts.hpp
│   ├── ⚡ ui_03_dragDrop.cpp
│   ├── ⚡ ui_03_dragDrop.hpp
│   ├── ⚡ ui_04_dialogTraducao.cpp
│   ├── ⚡ ui_04_dialogTraducao.hpp
│   ├── ⚡ ui_05_OpcoesSobre.cpp
│   ├── ⚡ ui_05_OpcoesSobre.hpp
│   ├── ⚡ ui_06_SobreDialog.cpp
│   ├── ⚡ ui_06_SobreDialog.hpp
│   ├── ⚡ ui_07_Manual.cpp
│   ├── ⚡ ui_07_Manual.hpp
│   ├── ⚡ ui_08_Release_en_US.cpp
│   ├── ⚡ ui_08_Release_en_US.hpp
│   ├── ⚡ ui_09_Lancamento_pt_BR.cpp
│   ├── ⚡ ui_09_Lancamento_pt_BR.hpp
│   ├── ⚡ ui_10_TermosAceiteDialog.cpp
│   └── ⚡ ui_10_TermosAceiteDialog.hpp
├── 📁 InterfaceCore
│   ├── 📁 GerenciadorInterfaceGrafica
│   │   ├── ⚡ ginter_01_init_menu.cpp
│   │   ├── ⚡ ginter_01_init_menu.hpp
│   │   ├── ⚡ ginter_02_update_compression_menus.cpp
│   │   ├── ⚡ ginter_02_update_compression_menus.hpp
│   │   ├── ⚡ ginter_03_mudar_idioma.cpp
│   │   ├── ⚡ ginter_03_mudar_idioma.hpp
│   │   ├── ⚡ ginter_04_retranslateUi.cpp
│   │   ├── ⚡ ginter_04_retranslateUi.hpp
│   │   ├── ⚡ ginter_05_init_ui.cpp
│   │   ├── ⚡ ginter_05_init_ui.hpp
│   │   ├── ⚡ ginter_06_create_widget_with_layout.cpp
│   │   ├── ⚡ ginter_06_create_widget_with_layout.hpp
│   │   ├── ⚡ ginter_07_create_main_layout_1.cpp
│   │   ├── ⚡ ginter_07_create_main_layout_1.hpp
│   │   ├── ⚡ ginter_08_create_first_quadrant.cpp
│   │   ├── ⚡ ginter_08_create_first_quadrant.hpp
│   │   ├── ⚡ ginter_09_create_second_quadrant.cpp
│   │   ├── ⚡ ginter_09_create_second_quadrant.hpp
│   │   ├── ⚡ ginter_10_rebuild_method_layouts.cpp
│   │   ├── ⚡ ginter_10_rebuild_method_layouts.hpp
│   │   ├── ⚡ ginter_11_create_main_layout_2.cpp
│   │   ├── ⚡ ginter_11_create_main_layout_2.hpp
│   │   ├── ⚡ ginter_12_create_third_quadrant.cpp
│   │   ├── ⚡ ginter_12_create_third_quadrant.hpp
│   │   ├── ⚡ ginter_13_create_scroll_area.cpp
│   │   ├── ⚡ ginter_13_create_scroll_area.hpp
│   │   ├── ⚡ ginter_14_create_button.cpp
│   │   ├── ⚡ ginter_14_create_button.hpp
│   │   ├── ⚡ ginter_15_create_method_checkboxes.cpp
│   │   ├── ⚡ ginter_15_create_method_checkboxes.hpp
│   │   ├── ⚡ ginter_16_on_method_toggled.cpp
│   │   ├── ⚡ ginter_16_on_method_toggled.hpp
│   │   ├── ⚡ ginter_17_adjust_scroll_area.cpp
│   │   ├── ⚡ ginter_17_adjust_scroll_area.hpp
│   │   ├── ⚡ ginter_18_remove_layout_widgets.cpp
│   │   ├── ⚡ ginter_18_remove_layout_widgets.hpp
│   │   ├── ⚡ ginter_19_closeEvent.cpp
│   │   ├── ⚡ ginter_19_closeEvent.hpp
│   │   ├── ⚡ ginter_20_exibir_sobre.cpp
│   │   ├── ⚡ ginter_20_exibir_sobre.hpp
│   │   ├── ⚡ ginter_21_toggle_segundo_layout.cpp
│   │   ├── ⚡ ginter_21_toggle_segundo_layout.hpp
│   │   ├── ⚡ ginter_22_create_scroll_area_2.cpp
│   │   ├── ⚡ ginter_22_create_scroll_area_2.hpp
│   │   ├── ⚡ ginter_23_create_first_quadrant_2.cpp
│   │   ├── ⚡ ginter_23_create_first_quadrant_2.hpp
│   │   ├── ⚡ ginter_24_create_second_quadrant_2.cpp
│   │   ├── ⚡ ginter_24_create_second_quadrant_2.hpp
│   │   ├── ⚡ ginter_25_create_method_checkboxes_2.cpp
│   │   ├── ⚡ ginter_25_create_method_checkboxes_2.hpp
│   │   ├── ⚡ ginter_26_on_method_toggled_2.cpp
│   │   ├── ⚡ ginter_26_on_method_toggled_2.hpp
│   │   ├── ⚡ ginter_27_adapt_layout_orientation.cpp
│   │   └── ⚡ ginter_27_adapt_layout_orientation.hpp
│   ├── ⚡ intercore_01_InterfaceGrafica.cpp
│   └── ⚡ intercore_01_InterfaceGrafica.hpp
├── 📁 MotoresCompressao
│   ├── ⚡ mtcomp_01_metodosCompressao.cpp
│   ├── ⚡ mtcomp_01_metodosCompressao.hpp
│   ├── ⚡ mtcomp_02_motoresCompressao.cpp
│   └── ⚡ mtcomp_02_motoresCompressao.hpp
├── 📁 assets
│   ├── 📁 ABOUT
│   │   ├── 📄 ABOUT_en_US.txt
│   │   ├── 📄 ABOUT_pt_BR.txt
│   │   ├── 📄 History_APP_en_US.txt
│   │   └── 📄 History_APP_pt_BR.txt
│   ├── 📁 CLC
│   │   ├── 📄 CLC_en_US - Compression Manager.txt
│   │   └── 📄 CLC_pt_BR - Compression Manager.txt
│   ├── 📁 COPYRIGHT
│   │   ├── 📄 AVISO DE COPYRIGHT E SINAL DISTINTIVO_pt_BR.txt
│   │   └── 📄 COPYRIGHT AND DISTINCTIVE SIGN NOTICE_en_US.txt
│   ├── 📁 EULA
│   │   ├── 📄 EULA_en_US - Compression Manager.txt
│   │   └── 📄 EULA_pt_BR - Compression Manager.txt
│   ├── 📁 LICENSES
│   │   ├── 📄 Apache License Version 2.0.txt
│   │   ├── 📄 BSD License Clause-2.txt
│   │   ├── 📄 BSD License Clause-3.txt
│   │   ├── 📄 GNU AFFERO GENERAL PUBLIC LICENSE Version 3.txt
│   │   ├── 📄 GNU GENERAL PUBLIC LICENSE Version 3.txt
│   │   ├── 📄 GNU LESSER GENERAL PUBLIC LICENSE Version 2.1.txt
│   │   ├── 📄 GNU LESSER GENERAL PUBLIC LICENSE Version 3.txt
│   │   ├── 📄 ISC LICENSE.txt
│   │   ├── 📄 License.txt
│   │   └── 📄 MIT License.txt
│   ├── 📁 NOTICES
│   │   ├── 📄 NOTICE_en_US.txt
│   │   └── 📄 NOTICE_pt_BR.txt
│   ├── 📁 PRIVACY_POLICY
│   │   ├── 📄 Privacy_Policy_en_US.txt
│   │   └── 📄 Privacy_Policy_pt_BR.txt
│   ├── 📁 RELEASE
│   │   ├── 📄 RELEASE NOTES_Standard_en_US.txt
│   │   ├── 📄 RELEASE NOTES_Standard_pt_BR.txt
│   │   ├── 📄 RELEASE NOTES_en_US.txt
│   │   └── 📄 RELEASE NOTES_pt_BR.txt
│   └── 📁 icones
│       ├── 📄 Compression_Manager.rc
│       ├── 📄 Manager-BackUp.ico
│       ├── 🖼️ Manager-BackUp.png
│       ├── 📄 Manager-BackUp1.ico
│       ├── 🖼️ Manager-BackUp1.png
│       ├── 🖼️ Manager-BackUp_1080-1080.png
│       ├── 🖼️ Manager-BackUp_1440-2160.png
│       ├── 🖼️ Manager-BackUp_150-150.png
│       ├── 🖼️ Manager-BackUp_1920-1080.png
│       ├── 🖼️ Manager-BackUp_2160-2160.png
│       ├── 🖼️ Manager-BackUp_300-300.png
│       ├── 🖼️ Manager-BackUp_3840-2160.png
│       ├── 🖼️ Manager-BackUp_584-800.png
│       ├── 🖼️ Manager-BackUp_71-71.png
│       ├── 📄 arquivo.ico
│       ├── 🖼️ arquivo.png
│       ├── 🖼️ clear_button2.png
│       ├── 🖼️ clear_button3.png
│       ├── 🖼️ extracao4.png
│       ├── 🖼️ interrogacao.png
│       ├── 🖼️ interrogacao_1.png
│       ├── 📄 pasta.ico
│       ├── 🖼️ pasta.png
│       ├── 📄 saida.ico
│       ├── 🖼️ saida.png
│       ├── 🖼️ sevenzip3.png
│       ├── 🖼️ tar1.png
│       ├── 🖼️ wim.png
│       ├── 🖼️ winrar3.png
│       └── 🖼️ winzip4.png
├── 📁 language
│   ├── 📁 translations
│   │   ├── 📄 manager_compression_en_US.qm
│   │   ├── 📄 manager_compression_en_US.ts
│   │   ├── 📄 manager_compression_pt_BR.qm
│   │   └── 📄 manager_compression_pt_BR.ts
│   ├── ⚡ tr_01_gerenciadorTraducao.cpp
│   └── ⚡ tr_01_gerenciadorTraducao.hpp
├── 📁 utils
│   ├── ⚡ ApplicationPathUtils.cpp
│   ├── ⚡ ApplicationPathUtils.hpp
│   ├── ⚡ CaminhoPersistenteUtils.cpp
│   ├── ⚡ CaminhoPersistenteUtils.hpp
│   ├── ⚡ IconUtils.cpp
│   ├── ⚡ IconUtils.hpp
│   ├── ⚡ LogManager.cpp
│   └── ⚡ LogManager.hpp
├── ⚡ src_01_InicializadorMain.cpp
└── ⚡ src_01_InicializadorMain.hpp
```

**Root Path:** `Compression_Manager_cpp\tests`

```
├── 📄 CMakeLists.txt
├── ⚡ test_01_framework_plugins_env.cpp
├── ⚡ test_02_utils_paths_logging.cpp
├── ⚡ test_03_i18n_translations.cpp
├── ⚡ test_04_assets_legal_licensing.cpp
├── ⚡ test_05_compression_methods_config.cpp
├── ⚡ test_06_dragdrop_uipi_widgets.cpp
├── ⚡ test_07_engines_e2e_archiving.cpp
├── ⚡ test_08_ui_full_edition.cpp
├── ⚡ test_09_ui_standard_edition.cpp
├── ⚡ test_10_repo_integrity_hygiene.cpp
└── ⚡ test_common.hpp
```

**Root Path:** `Compression_Manager_cpp\docs`

```
├── 📁 images
│   ├── 🖼️ banner.png
│   └── 🖼️ logo.png
├── 📝 architecture.md
├── 📝 compliance.md
├── 📝 licensing.md
├── 📝 privacy-policy.md
├── 📝 release-v2026.12.1.0.md
├── 📝 security-model.md
├── 📝 suggested-issues.md
├── 📝 technical-audit-and-roadmap.md
└── 📝 user-guide.md
```

**Root Path:** `Compression_Manager_cpp\images`

```
└── 📁 interfaces
    ├── 📁 en_US
    │   ├── 🖼️ Captura de tela 2026-11-25 225350.png
    │   ├── 🖼️ Captura de tela 2026-11-25 225424.png
    │   ├── 🖼️ Captura de tela 2026-11-25 234335.png
    │   └── 🖼️ Captura de tela 2026-11-25 234400.png
    └── 📁 pt_BR
        ├── 🖼️ Captura de tela 2026-11-25 225228.png
        ├── 🖼️ Captura de tela 2026-11-25 225321.png
        ├── 🖼️ Captura de tela 2026-11-25 234257.png
        └── 🖼️ Captura de tela 2026-11-25 234315.png
```

**Root Path:** `Compression_Manager_cpp\.github`

```
├── 📁 ISSUE_TEMPLATE
│   ├── 📝 bug_report.md
│   ├── ⚙️ config.yml
│   ├── 📝 feature_request.md
│   └── 📝 question.md
├── 📁 workflows
│   └── ⚙️ update-readme-version.yml
└── 📝 PULL_REQUEST_TEMPLATE.md
```
