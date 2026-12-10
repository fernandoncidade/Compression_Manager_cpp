# Guia de Contribuição / Contributing Guide — Compression Manager

<p align="center">
  <b>Selecione o idioma / Select language:</b><br>
  <a href="#ptbr">🇧🇷 Português (BR)</a> | <a href="#enus">🇺🇸 English (US)</a>
</p>

---

## <a id="ptbr"></a>🇧🇷 Português (BR)

<details open>
<summary>Clique para expandir / recolher as instruções em português</summary><br>

# Contribuindo com o Compression Manager

**Versão:** `2026.12.1.0`  
**Data:** `1 de dezembro de 2026`  

Agradecemos muito pelo seu interesse em contribuir com o **Compression Manager**! Sua colaboração fortalece uma ferramenta gratuita, aberta, local e transparente para gerenciamento e arquivamento multiformato no Windows.

> [!NOTE]
> **Sobre o Desenvolvimento, Suporte e Contribuições Externas:**  
> Este projeto é concebido e mantido pelo autor como iniciativa pessoal e voluntária de desenvolvimento em C++23 e Qt 6.  
> Sugestões, *Issues* e *Pull Requests (PRs)* são sempre bem-vindos! No entanto, a revisão de código e a incorporação de alterações ocorrem no ritmo disponível do autor e sem garantia de prazo. Conforme assegurado pela licença **GNU AGPLv3 (`AGPL-3.0-only`)**, você tem liberdade para criar um *Fork* do código-fonte público, devendo utilizar sua própria identidade visual, marca, política de privacidade e termos próprios em compilações de terceiros ([`docs/licensing.md`](docs/licensing.md#ptbr)).

---

## 1. Código de Conduta

Ao participar deste projeto, você concorda em respeitar nosso [Código de Conduta](CODE_OF_CONDUCT.md#ptbr).

---

## 2. Acordo de Licença de Contribuição (*Inbound Dual-License Grant / CLA*)

Para manter a integridade do modelo assimétrico/híbrido do **Compression Manager** (código público sob **GNU AGPLv3 — `AGPL-3.0-only`** na Via A e distribuição binária oficial gratuita na Microsoft Store sob **EULA Oficial** + eventuais exceções comerciais B2B via **CLC** na Via B), ao submeter qualquer *Pull Request*, *patch*, código, tradução ou sugestão aceita neste repositório, você declara e concorda que:

1. **Titularidade e Autorização:** Sua contribuição é obra original sua (ou você possui autorização expressa do titular) e não viola direitos autorais, patentes, marcas ou segredos de terceiros.
2. **Concessão de Licença Dupla (*Inbound License Grant*):** Você retém a titularidade autoral de sua contribuição, mas concede ao mantenedor original **Fernando Nillsson Cidade** uma licença **perpétua, mundial, não exclusiva, gratuita, irrevogável e transferível** para usar, reproduzir, modificar, compilar, distribuir e sublicenciar sua contribuição:
   - Sob a **GNU Affero General Public License v3 (`AGPL-3.0-only`)** no repositório público; **e**
   - Sob o **EULA Oficial** do aplicativo (pacotes gratuitos oficiais da Microsoft Store e instaladores assinados pelo autor) e eventuais contratos comerciais sob medida previstos no **CLC**.
3. **Identidade:** Contribuições aprovadas preservam o registro de autoria no histórico Git, sem cessão de vínculo empregatício ou expectativa de remuneração.

---

## 3. Formas de Contribuir

Você pode colaborar em diversas frentes (veja também [`docs/suggested-issues.md`](docs/suggested-issues.md#ptbr)):
- **Relatar Bugs:** Identifique problemas de interface, transições de layout, tratamento de caminhos especiais, detecção de motores ou empacotamento MSVC/MinGW.
- **Expandir Testes Automatizados (`tests/`):** Amplie a suíte de engenharia existente (`test_01`–`test_10` em `Qt6::Test` + `CTest`) cobrindo ambos os produtos (**Standard** e **Full**) e cenários adicionais de segurança e estresse.
- **Endurecimento de Persistência e Segurança:** Escrita atômica com `QSaveFile`, rotação limitada de logs no `LogManager` e novas validações defensivas.
- **Aprimorar Traduções:** Catálogos `.ts` em `source/language/translations/`.

---

## 4. Configuração do Ambiente de Desenvolvimento

### 4.1. Pré-requisitos
- **Sistema Operacional:** Windows 10 (`17763+`) / Windows 11 x64
- **Compilador C++23:** **MSVC x64** (`14.52.37025`, VS 18 Build Tools, Windows SDK `10.0.28000.0`) e/ou **MinGW-w64 x64** (GCC `15.1.0` em `C:\Qt\Tools\mingw1510_64`)
- **Qt 6.12.0:** Módulos `Core`, `Gui`, `Widgets`, `Test`, `LinguistTools` (`msvc2022_64` e `mingw_64`)
- **CMake, MSBuild & Ninja:** CMake `3.28+`, Visual Studio 18 2026 / MSBuild (MSVC puro) e Ninja `1.13+` (MinGW)
- **Motores Externos para Deploy Local:** **7-Zip** instalado em `C:\Program Files\7-Zip` e (apenas para builds pessoais da Edição Full) **WinRAR** instalado em `C:\Program Files\WinRAR`
- **Empacotamento Opcional:** **Inno Setup 7** (`ISCC.exe`)

### 4.2. Compilando via Presets do CMake (`CMakePresets.json`) ou Tarefas do VS Code

No VS Code, você pode usar diretamente as 6 tarefas principais ordenadas em `.vscode/tasks.json` (`CM-FULL`, `CM-STANDARD` e `SUITE`, em MinGW e MSVC):

```powershell
# Clonar o repositório
git clone https://github.com/fernandoncidade/Compression_Manager_cpp.git
cd Compression_Manager_cpp

# Edição Standard (ENABLE_RAR_SUPPORT=OFF — Edição Oficial da Microsoft Store)
cmake --preset standard-msvc-release; cmake --build --preset standard-msvc-release --target Compression_ManagerDeploy --parallel
cmake --preset standard-mingw-release; cmake --build --preset standard-mingw-release --target Compression_ManagerDeploy --parallel

# Edição Full (ENABLE_RAR_SUPPORT=ON — Uso Pessoal/Local Apenas)
cmake --preset full-msvc-release; cmake --build --preset full-msvc-release --target Compression_ManagerDeploy --parallel
cmake --preset full-mingw-release; cmake --build --preset full-mingw-release --target Compression_ManagerDeploy --parallel

# Suíte de Testes Completa (Qt6::Test + CTest; sem distribuição externa)
cmake --preset suite-msvc-release; cmake --build --preset suite-msvc-release --target SuiteDeploy --parallel; ctest --preset suite-msvc-release --output-on-failure
cmake --preset suite-mingw-release; cmake --build --preset suite-mingw-release --target SuiteDeploy --parallel; ctest --preset suite-mingw-release --output-on-failure
```

---

## 5. Diretrizes Arquiteturais e Regras de Higiene

1. **Padrão de Linguagem e SPDX:** C++23 moderno (`std::unique_ptr`, `QPointer`, RAII, zero *raw owning pointers*), mantendo cabeçalho `// SPDX-License-Identifier: AGPL-3.0-only` em novos fontes C++/headers (`# SPDX-License-Identifier: AGPL-3.0-only` em scripts CMake/PowerShell).
2. **Separação Modular:**
   - `source/src_01_InicializadorMain.*`: Bootstrap, estilo nativo Qt 6, diálogo inicial de termos (`TermosAceiteDialog`) e `qt.conf`.
   - `source/InterfaceCore/`: Janela principal (`InterfaceGrafica`), menus, coordenação de layouts e adaptação de orientação (`ginter_01..27`).
   - `source/GerenciamentoUI/`: Widgets reutilizáveis (`DragDropListWidget` com ponte UIPI, `LayoutsCompressao`, `GerenciadorInterface`, `SobreDialog`, `ManualDialog`, `TermosAceiteDialog`).
   - `source/MotoresCompressao/`: Configuração persistente (`MetodoCompressao`), resolução de executáveis, validação anti-Zip Slip e classes `QThread` com `QProcess::start(exe, args)` (`mtcomp_01..02`).
   - `source/language/` e `source/utils/`: `GerenciadorTraducao`, caminhos persistentes, ícones e `LogManager`.
   - `tests/`: Suíte automatizada com 10 executáveis (`test_01`–`test_10`) cobrindo plugins, i18n, licenciamento, motores E2E, Zip Slip e integridade.
   - `cmake/` e `library/`: Scripts de distribuição ultralimpa e instaladores.
3. **Proibições Absolutas:**
   - Nunca incluir `rarreg.key`, senhas, thumbprints de certificados, Store IDs ou chaves de licenciamento no repositório ou em scripts de deploy/instalador.
   - Nunca misturar DLLs MSVC e MinGW na mesma pasta de distribuição nem embutir `vc_redist.x64.exe`.
   - Nunca incluir logotipos/marcas registradas de terceiros em `source/assets/icones/`.
   - Manter a Edição Standard (`ENABLE_RAR_SUPPORT=0`) 100% isenta de referências a RAR/WinRAR.

---

## 6. Processo de Submissão de Pull Requests

1. Crie uma branch a partir de `main` (`git checkout -b feat/minha-melhoria`).
2. Verifique que suas alterações mantêm compatibilidade tanto com **MSVC** quanto com **MinGW** nas edições **Standard** e **Full**.
3. Execute `ctest --preset suite-msvc-release --output-on-failure`, `ctest --preset suite-mingw-release --output-on-failure`, recompile traduções com `lrelease.exe` se alterou `.ts`, e valide as distribuições com `.\cmake\gerar_distribuicoes_limpas.ps1`.
4. Abra o Pull Request usando o template padrão em `.github/PULL_REQUEST_TEMPLATE.md`.

</details>

---

## <a id="enus"></a>🇺🇸 English (US)

<details open>
<summary>Click to expand / collapse instructions in English</summary><br>

# Contributing to Compression Manager

**Version:** `2026.12.1.0`  
**Date:** `December 1, 2026`  

Thank you for your interest in contributing to **Compression Manager**! Your collaboration helps improve a free, open, local-first multiformat archiving utility for Windows.

> [!NOTE]
> **Development Context, Support & External Contributions:**  
> This project is developed and maintained by the author as a personal, voluntary C++23 and Qt 6 software initiative.  
> Suggestions, *Issues*, and *Pull Requests (PRs)* are always welcome! However, code reviews and merges proceed strictly at the author's available pace with no guaranteed timeline. Under **GNU AGPLv3 (`AGPL-3.0-only`)**, you may fork the public source code, provided third-party builds supply their own visual identity, branding, privacy policy, and terms ([`docs/licensing.md`](docs/licensing.md#enus)).

---

## 1. Code of Conduct

By participating in this project, you agree to abide by our [Code of Conduct](CODE_OF_CONDUCT.md#enus).

---

## 2. Contributor License Grant (*Inbound Dual-License Grant / CLA*)

To preserve the integrity of **Compression Manager**'s asymmetric/hybrid licensing model (public source under **GNU AGPLv3 — `AGPL-3.0-only`** on Track A and official free Microsoft Store distribution under the **Official EULA** + optional bespoke B2B exceptions via **CLC** on Track B), by submitting any Pull Request, patch, code, translation, or accepted contribution to this repository, you represent and agree that:

1. **Originality & Authority:** Your contribution is your original work (or you hold express authorization from the copyright owner) and does not infringe third-party copyrights, patents, trademarks, or trade secrets.
2. **Inbound Dual-License Grant:** You retain copyright ownership of your contribution, while granting the original maintainer **Fernando Nillsson Cidade** a **perpetual, worldwide, non-exclusive, royalty-free, irrevocable, and transferable** license to use, reproduce, modify, compile, distribute, and sublicense your contribution under:
   - **GNU Affero General Public License v3 (`AGPL-3.0-only`)** in the public repository; **and**
   - The application's **Official EULA** (official free Microsoft Store packages and author-signed installers) as well as custom commercial licensing exceptions under the **CLC**.
3. **Attribution:** Accepted contributions retain Git authorship attribution without creating any employment relationship or compensation claim.

---

## 3. Ways to Contribute

You can contribute across several tracked areas (see [`docs/suggested-issues.md`](docs/suggested-issues.md#enus)):
- **Bug Reports:** Identify UI glitches, Dual Layout / maximized transition edge cases, special-path handling bugs, engine detection failures, or MSVC/MinGW packaging defects.
- **Expand Automated Tests (`tests/`):** Expand the existing 10-executable engineering suite (`test_01`–`test_10` built on `Qt6::Test` + `CTest`) covering both **Standard** and **Full** editions and additional security/stress scenarios.
- **Persistence & Security Hardening:** Adopt atomic `QSaveFile` config writes, implement bounded log rotation in `LogManager`, and add defensive validation checks.
- **Localization:** Improve `.ts` translation catalogs in `source/language/translations/`.

---

## 4. Development Environment Setup

### 4.1. Prerequisites
- **Operating System:** Windows 10 (`17763+`) / Windows 11 x64
- **C++23 Compiler:** **MSVC x64** (`14.52.37025`, VS 18 Build Tools, Windows SDK `10.0.28000.0`) and/or **MinGW-w64 x64** (GCC `15.1.0` at `C:\Qt\Tools\mingw1510_64`)
- **Qt 6.12.0:** Modules `Core`, `Gui`, `Widgets`, `Test`, `LinguistTools` (`msvc2022_64` and `mingw_64`)
- **CMake, MSBuild & Ninja:** CMake `3.28+`, Visual Studio 18 2026 / MSBuild (pure MSVC), and Ninja `1.13+` (MinGW)
- **External Archiving Engines:** **7-Zip** at `C:\Program Files\7-Zip` and (strictly for personal local Full Edition builds) **WinRAR** at `C:\Program Files\WinRAR`
- **Optional Installer Tooling:** **Inno Setup 7** (`ISCC.exe`)

### 4.2. Building with CMake Presets (`CMakePresets.json`) or VS Code Tasks

Inside VS Code, you can directly run the 6 ordered main tasks in `.vscode/tasks.json` (`CM-FULL`, `CM-STANDARD`, and `SUITE` across MinGW & MSVC):

```powershell
# Clone repository
git clone https://github.com/fernandoncidade/Compression_Manager_cpp.git
cd Compression_Manager_cpp

# Standard Edition (ENABLE_RAR_SUPPORT=OFF — Official Microsoft Store Edition)
cmake --preset standard-msvc-release; cmake --build --preset standard-msvc-release --target Compression_ManagerDeploy --parallel
cmake --preset standard-mingw-release; cmake --build --preset standard-mingw-release --target Compression_ManagerDeploy --parallel

# Full Edition (ENABLE_RAR_SUPPORT=ON — Personal/Local Builds Only)
cmake --preset full-msvc-release; cmake --build --preset full-msvc-release --target Compression_ManagerDeploy --parallel
cmake --preset full-mingw-release; cmake --build --preset full-mingw-release --target Compression_ManagerDeploy --parallel

# Full Engineering Test Suite (Qt6::Test + CTest; zero external distribution)
cmake --preset suite-msvc-release; cmake --build --preset suite-msvc-release --target SuiteDeploy --parallel; ctest --preset suite-msvc-release --output-on-failure
cmake --preset suite-mingw-release; cmake --build --preset suite-mingw-release --target SuiteDeploy --parallel; ctest --preset suite-mingw-release --output-on-failure
```

---

## 5. Architectural & Hygiene Rules

1. **Language Standard & SPDX:** Modern C++23 (`std::unique_ptr`, `QPointer`, RAII, no manual owning raw pointers), including `// SPDX-License-Identifier: AGPL-3.0-only` on C++/header files (`# SPDX-License-Identifier: AGPL-3.0-only` on CMake/PowerShell scripts).
2. **Modular Separation:**
   - `source/src_01_InicializadorMain.*`: Platform initialization, native Qt 6 style selection, first-run terms modal (`TermosAceiteDialog`), and `qt.conf` setup.
   - `source/InterfaceCore/`: Main window (`InterfaceGrafica`), menus, Dual Layout choreography, and orientation adaptation (`ginter_01..27`).
   - `source/GerenciamentoUI/`: UI managers and widgets (`DragDropListWidget` with UIPI bridge, `LayoutsCompressao`, `GerenciadorInterface`, `SobreDialog`, `ManualDialog`, `TermosAceiteDialog`).
   - `source/MotoresCompressao/`: Format preference persistence (`MetodoCompressao`), engine lookup, anti-Zip Slip validator, and argument-safe `QThread` / `QProcess::start(exe, args)` workers (`mtcomp_01..02`).
   - `source/language/` and `source/utils/`: `GerenciadorTraducao`, persistent path helpers, icons, and `LogManager`.
   - `tests/`: Automated 10-executable engineering suite (`test_01`–`test_10`) covering plugins, i18n, licensing, E2E archiving/extraction, Zip Slip, and hygiene.
   - `cmake/` and `library/`: Ultra-lean deployment scripts and installers.
3. **Strict Prohibitions:**
   - Never commit or deploy `rarreg.key`, passwords, certificate thumbprints, Store IDs, or personal registration keys.
   - Never mix MSVC and MinGW runtime DLLs in the same distribution or bundle `vc_redist.x64.exe`.
   - Never include third-party trademarked logos under `source/assets/icones/`.
   - Keep Standard Edition (`ENABLE_RAR_SUPPORT=0`) 100% free of RAR/WinRAR references.

---

## 6. Pull Request Process

1. Create a feature branch from `main` (`git checkout -b feat/my-improvement`).
2. Verify builds across both **MSVC** and **MinGW** for **Standard** and **Full** editions.
3. Run `ctest --preset suite-msvc-release --output-on-failure`, `ctest --preset suite-mingw-release --output-on-failure`, recompile translations with `lrelease.exe` when updating `.ts` files, and inspect clean distributions with `.\cmake\gerar_distribuicoes_limpas.ps1`.
4. Submit your PR following `.github/PULL_REQUEST_TEMPLATE.md`.

</details>
