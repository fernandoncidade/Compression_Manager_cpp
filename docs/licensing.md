# Licenciamento e Esclarecimento Comercial / Licensing & Commercial Model — Compression Manager

<p align="center">
  <b>Selecione o idioma / Select language:</b><br>
  <a href="#ptbr">🇧🇷 Português (BR)</a> | <a href="#enus">🇺🇸 English (US)</a>
</p>

---

## <a id="ptbr"></a>🇧🇷 Português (BR)

<details open>
<summary>Clique para expandir / recolher o documento de licenciamento em português</summary><br>

# Compression Manager — Licenciamento, Termos de Código Aberto e Esclarecimento Comercial

**Versão:** `2026.12.1.0`  
**Data:** `1 de dezembro de 2026`  
**Licença do Código-Fonte:** GNU Affero General Public License v3 (`AGPL-3.0-only`)  
**Autor e Detentor dos Direitos Autorais:** Fernando Nillsson Cidade  

---

## 1. Visão Geral do Modelo Assimétrico / Híbrido

O **Compression Manager** adota um modelo assimétrico transparente baseado na autoria exclusiva do código original em C++23 / Qt 6.12.0, conciliando o copyleft forte do código-fonte público com a distribuição gratuita oficial da **Edição Standard** na Microsoft Store e nos instaladores do autor:

| Componente | Licença / Instrumento | Usos Permitidos e Condições |
|---|---|---|
| **Código-Fonte Original (`main.cpp`, `source/`, `cmake/`, `tests/`)** | [GNU AGPLv3 (`AGPL-3.0-only`)](../LICENSE) | 100% Livre: uso, estudo, auditoria, compilação (Edição Standard e Edição Full, MSVC ou MinGW), modificação e redistribuição sob termos copyleft estritos da GNU AGPLv3 (sem cláusula *or-later*). |
| **Documentação, Manuais e Identidade Visual (`docs/`, `MANUAL.md`, `History_APP`, `source/assets/`, `Manager-BackUp.ico`, `docs/images/*`)** | Autoria do Projeto — Todos os Direitos Reservados (Diretriz 3.1) | Materiais institucionais, manuais e identidade visual reservados prospectivamente ao autor (preservada a irrevogabilidade das versões históricas no Git nos termos da AGPLv3 Seção 2). Forks devem utilizar marca, política de privacidade e termos próprios. |
| **Binários Compilados por Terceiros (via Código)** | GNU AGPLv3 (`AGPL-3.0-only`) | Livres para compilar, empacotar e redistribuir sob responsabilidade integral do terceiro distribuidor, cumprindo a GNU AGPLv3 e as atribuições/ofertas LGPL de terceiros. |
| **Binário Oficial Gratuito do Autor (Microsoft Store — Edição Standard)** | [EULA Oficial](../source/assets/EULA/EULA_pt_BR%20-%20Compression%20Manager.txt) (substitui o SALT via ADA Seção 4.i) + [CLC](../source/assets/CLC/CLC_pt_BR%20-%20Compression%20Manager.txt) | Distribuição gratuita oficial exclusivamente na **Edição Standard** (ou comercial B2B sob medida via contrato CLC). Substitui expressamente o SALT da loja, preserva a exceção LGPLv3 Seção 4 (Qt6) e inclui oferta de código LGPL v2.1+ (7-Zip). |
| **Framework Qt 6.12.0** | [GNU LGPLv3](../source/assets/LICENSES/GNU%20LESSER%20GENERAL%20PUBLIC%20LICENSE%20Version%203.txt) (Seção 4) | Linkagem dinâmica (`Qt6Core.dll`, `Qt6Gui.dll`, `Qt6Widgets.dll` e plugins), preservando integralmente os direitos de modificação, substituição ABI-compatível e depuração previstos na Seção 4 da LGPLv3. |
| **Motor 7-Zip `26.06` (Standard e Full)** | GNU LGPL v2.1+ / BSD-2 / BSD-3 + restrição upstream unRAR ([`License.txt`](../source/assets/LICENSES/License.txt)) | Executado estritamente como processo externo separado via `QProcess` (*mere aggregation* sob GNU AGPLv3 Seção 5, sem vinculação em memória). Acompanha oferta pública e escrita de 3 anos para o código-fonte LGPL v2.1+ do 7-Zip `26.06`. |
| **Motor WinRAR (Apenas Edição Full Pessoal)** | Licença Proprietária (win.rar GmbH / Alexander Roshal) | Exclusivo de compilações locais/pessoais de usuários com instalação e licença próprias do WinRAR. **Nunca publicado na Microsoft Store**, **nunca inclui `rarreg.key`** e **estritamente ausente** na **Edição Standard** (`ENABLE_RAR_SUPPORT=0`). |

---

## 2. Direitos de Código Aberto (GNU AGPLv3 — `AGPL-3.0-only`)

Todo o código-fonte original do Compression Manager em **C++23** e **Qt 6.12.0** — abrangendo a interface gráfica (`InterfaceCore`, `GerenciamentoUI`), a orquestração assíncrona dos motores (`MotoresCompressao`), traduções (`language`), utilitários (`utils`), suíte de testes (`tests/`), scripts CMake (`cmake/`) e empacotamento — está licenciado exclusivamente sob a versão 3 da **GNU Affero General Public License (`AGPL-3.0-only`)**:

```text
Compression Manager — Multiformat File Archiver and Compression Suite
Copyright (c) 2025-2026 Fernando Nillsson Cidade

This program is free software: you can redistribute it and/or modify it under
the terms of the GNU Affero General Public License as published by the Free
Software Foundation, version 3 of the License (SPDX: AGPL-3.0-only).

This program is distributed in the hope that it will be useful, but WITHOUT ANY
WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR
A PARTICULAR PURPOSE. See the GNU Affero General Public License for more details.

You should have received a copy of the GNU Affero General Public License along
with this program. If not, see <https://www.gnu.org/licenses/>.
```

---

## 3. Separação entre Código-Fonte, Documentação e Identidade Visual (Diretriz 3.1)

Em conformidade com [`AVISO DE COPYRIGHT E SINAL DISTINTIVO_pt_BR.txt`](../source/assets/COPYRIGHT/AVISO%20DE%20COPYRIGHT%20E%20SINAL%20DISTINTIVO_pt_BR.txt) e com as Seções 2 e 7(e) da GNU AGPLv3:

1. **Irrevogabilidade Histórica vs. Reserva Prospectiva:** As permissões concedidas sob a GNU AGPLv3 para commits anteriores preservam-se irrevogáveis nos termos da Seção 2 da licença. Prospectivamente, manuais (`docs/`, `MANUAL.md`), narrativa histórica (`History_APP_*.txt`), documentação jurídica/institucional de `source/assets/` e ativos visuais (`Manager-BackUp.ico`, `docs/images/*`, sinal distintivo em uso `"COMPRESSION MANAGER"`) são reservados ao autor (**Todos os Direitos Reservados**).
2. **Forks e Compilações Independentes:** Desenvolvedores que criarem forks a partir do código aberto `AGPL-3.0-only` devem substituir o nome/sinal distintivo, os ícones de marca do projeto, os textos jurídicos e a política de privacidade por seus próprios instrumentos, não podendo fazer suas compilações passarem pelo aplicativo oficial do autor na Microsoft Store.
3. **Agregação Externa do 7-Zip (AGPLv3 Seção 5):** O utilitário `7z.dll` contém código upstream sob *GNU LGPL com restrição unRAR* (incompatível com combinação em obra única AGPLv3 sob a Seção 10). Por isso, o Compression Manager invoca `7zG.exe` / `7z.exe` estritamente como processos externos independentes via `QProcess` (*mere aggregation*, AGPLv3 Seção 5), sem qualquer vinculação em memória.

---

## 4. Segregação de Edições (Standard vs. Full) e Licenciamento de Motores

1. **Edição Standard (`ENABLE_RAR_SUPPORT=OFF` / `0`) — ÚNICA Edição da Microsoft Store:**
   - Suporta formatos abertos (**ZIP**, **7Z**, **TAR** e **WIM**) e extração multiformato por invocação externa do **7-Zip `26.06`** (`7zG.exe`, `7z.exe`, `7z.dll`).
   - **Zero** código, binário ou ícone do **WinRAR**. Transparente quanto à composição interna do `7z.dll` upstream (GNU LGPL v2.1+, BSD-2-Clause, BSD-3-Clause e restrição unRAR de Alexander Roshal), acompanhada de oferta escrita de código-fonte LGPL v2.1+ válida por 3 anos.
2. **Edição Full (`ENABLE_RAR_SUPPORT=ON` / `1`) — Uso Local/Pessoal Apenas:**
   - Variante destinada exclusivamente a compilações locais/pessoais de usuários que possuam instalação e licença legítimas próprias do **WinRAR** (`WinRAR.exe`).
   - **Nunca** é publicada na Microsoft Store e **jamais empacota `rarreg.key`** ou arquivos auxiliares proprietários desnecessários (`*.chm`, extensões de shell ou desinstaladores).

---

## 5. Checklist de Conformidade e Submissão Microsoft Store (MSIX / Partner Center)

Este checklist consolida o mapeamento documental compatível com [`library/AppxManifest.xml`](../library/AppxManifest.xml) e as **Microsoft Store Policies v7.20**:

| Item do Partner Center | Status Documental / Referência no Repositório | Observação Operacional |
|---|---|---|
| **Identidade MSIX** | Configurada no manifesto oficial da loja (`x64`) | Declarada em [`library/AppxManifest.xml`](../library/AppxManifest.xml) (identificadores específicos de pacote e publicador omitidos da documentação pública por segurança). |
| **Edição Publicada** | **Edição Standard (`ENABLE_RAR_SUPPORT=0`)** | Distribuição gratuita oficial na Microsoft Store (7-Zip via `QProcess`, sem WinRAR). |
| **Categoria (Obrigatório)** | Sugerido: *Utilitários e ferramentas* | Configurar na seção *Propriedades*. |
| **Substituição do SALT (ADA Seção 4.i)** | [EULA Oficial](../source/assets/EULA/EULA_pt_BR%20-%20Compression%20Manager.txt) | Substitui o SALT padrão da Store para assegurar conformidade com LGPLv3 Seção 4 (Qt6) e LGPL v2.1+ (7-Zip). |
| **URL da Política de Privacidade (Política 10.5.1)** | [`docs/privacy-policy.md`](privacy-policy.md#ptbr) e [`Privacy_Policy_pt_BR.txt`](../source/assets/PRIVACY_POLICY/Privacy_Policy_pt_BR.txt) | Declara operação 100% offline, independência frente à Microsoft e transparência sobre *Error Reporting Data* / *App Analytics* da loja (ADA Seção 9.b). |
| **Site Oficial (Recomendado)** | `https://github.com/fernandoncidade/Compression_Manager_cpp` | Aponta para o repositório oficial do desenvolvedor. |
| **Suporte ao Cliente (Recomendado)** | `linceu_lighthouse@outlook.com` / GitHub Issues | **A Microsoft não presta suporte técnico ao cliente**; suporte voluntário best-effort pelo autor. |
| **Capacidade Restrita (`runFullTrust`)** | Declarada em [`library/AppxManifest.xml`](../library/AppxManifest.xml) | Necessária para aplicativo desktop nativo C++23 / Qt 6.12.0 e execução local dos binários `7zG.exe`/`7z.exe`. |
| **Desinstalação Limpa (Política 10.2.7)** | Documentada em `README.md`, `privacy-policy.md` e `EULA` | Remoção limpa por Configurações do Windows / Menu Iniciar sem serviços em segundo plano. |
| **Ícones e Listagens (`pt-BR` e `en-US`)** | Ícones autorais genéricos em [`source/assets/icones/`](../source/assets/icones) + capturas em [`images/interfaces/`](../images/interfaces/pt_BR) | Ícones livres de marcas registradas de terceiros (Política 11.2 / LPI) e descrição fiel da **Edição Standard**. |

### Textos Prontos para Preenchimento no Partner Center

- **Justificativa para Capacidade Restrita (`runFullTrust` — Notes for Certification):**
  > *Compression Manager (Standard Edition) is a native Win32 C++23 / Qt 6.12.0 desktop file archiving, safe extraction, and checksum verification application using standard Windows file/folder pickers and local external QProcess execution of bundled 7-Zip tools on user-selected paths. It operates 100% offline with zero telemetry, zero background services, and zero network requests.*

- **Direitos Autorais e Sinal Distintivo (`pt-BR`, máx. 200 caracteres):**
  > `© 2025-2026 Fernando Nillsson Cidade. Código sob GNU AGPLv3; binário oficial Store sob EULA próprio (substitui SALT). Qt 6 (LGPLv3 §4), 7-Zip (LGPLv2.1+/BSD).` *(158 caracteres)*

---

## 6. Esclarecimento Comercial (CLC), Salvaguarda Legal e Foro ("AS IS")

- **Licenciamento Comercial Sob Medida (CLC):** Empresas ou instituições que necessitem de exceção proprietária B2B às cláusulas copyleft da GNU AGPLv3 para integração fechada do código autoral podem consultar condições via `linceu_lighthouse@outlook.com` (sujeito às contribuições recebidas sob o *Inbound Dual-License Grant* em [`CONTRIBUTING.md`](../CONTRIBUTING.md#ptbr) e excluindo componentes de terceiros como Qt e 7-Zip).
- **Salvaguarda Legal e Foro (`EULA` Cláusulas 9–11):** Aplicativo gratuito fornecido **"NO ESTADO EM QUE SE ENCONTRA" ("AS IS")** na máxima extensão do art. 392 do Código Civil e Seções 15–16 da GNU AGPLv3, preservando expressamente a responsabilidade por **dolo** (CC art. 392), normas imperativas de consumo (**CDC arts. 14, 25, 46, 51 e 101, I — foro do domicílio do consumidor**) e a **Diretiva (UE) 2024/2853 art. 15** quando aplicável.

</details>

---

## <a id="enus"></a>🇺🇸 English (US)

<details open>
<summary>Click to expand / collapse licensing in English</summary><br>

# Compression Manager — Licensing, Open Source Terms & Commercial Clarification

**Version:** `2026.12.1.0`  
**Date:** `December 1, 2026`  
**Source Code License:** GNU Affero General Public License v3 (`AGPL-3.0-only`)  
**Author and Copyright Holder:** Fernando Nillsson Cidade  

---

## 1. Asymmetric / Hybrid Model Overview

**Compression Manager** adopts a transparent asymmetric model anchored in exclusive authorship of the original C++23 / Qt 6.12.0 codebase, harmonizing strong-copyleft source licensing with the free official **Standard Edition** binary distributed on the Microsoft Store and official installers:

| Component | License / Instrument | Permitted Uses & Conditions |
|---|---|---|
| **Original Source Code (`main.cpp`, `source/`, `cmake/`, `tests/`)** | [GNU AGPLv3 (`AGPL-3.0-only`)](../LICENSE) | 100% Free: inspect, audit, compile (Standard & Full editions, MSVC or MinGW), modify, and redistribute strictly under GNU AGPLv3 copyleft terms (no *or-later* clause). |
| **Documentation, Manuals & Visual Branding (`docs/`, `MANUAL.md`, `History_APP`, `source/assets/`, `Manager-BackUp.ico`, `docs/images/*`)** | Project Authorship — All Rights Reserved (Guideline 3.1) | Institutional compliance texts, manuals, and project visual identity prospectively reserved by the author (respecting irrevocability of prior Git history under AGPLv3 Section 2). Forks must supply their own branding, privacy policy, and terms. |
| **Third-Party Builds Compiled from Source** | GNU AGPLv3 (`AGPL-3.0-only`) | Free to compile, package, and redistribute under the builder's own responsibility while fulfilling GNU AGPLv3 and third-party LGPL attributions/source offers. |
| **Author's Official Free Binary (Microsoft Store — Standard Edition)** | [Official EULA](../source/assets/EULA/EULA_en_US%20-%20Compression%20Manager.txt) (supersedes SALT under ADA § 4.i) + [CLC](../source/assets/CLC/CLC_en_US%20-%20Compression%20Manager.txt) | Official free distribution strictly in **Standard Edition** (or bespoke B2B licensing via written CLC). Expressly replaces Store SALT, preserves LGPLv3 Section 4 (Qt6), and provides LGPL v2.1+ source offer (7-Zip). |
| **Qt 6.12.0 Framework** | [GNU LGPLv3](../source/assets/LICENSES/GNU%20LESSER%20GENERAL%20PUBLIC%20LICENSE%20Version%203.txt) (Section 4) | Dynamically linked (`Qt6Core.dll`, `Qt6Gui.dll`, `Qt6Widgets.dll`, plugins), preserving user freedoms to modify, replace with ABI-compatible builds, and debug under LGPLv3 Section 4. |
| **7-Zip `26.06` Engine (Standard & Full)** | GNU LGPL v2.1+ / BSD-2 / BSD-3 + upstream unRAR restriction ([`License.txt`](../source/assets/LICENSES/License.txt)) | Invoked strictly as an independent external process via `QProcess` (*mere aggregation* under GNU AGPLv3 Section 5, zero in-memory linking). Accompanied by public URLs and a 3-year written LGPL v2.1+ corresponding source offer. |
| **WinRAR Engine (Personal Full Edition Only)** | Proprietary License (win.rar GmbH / Alexander Roshal) | Strictly for personal/local builds by users holding their own legitimate WinRAR installation/license. **Never published on the Microsoft Store**, **never bundles `rarreg.key`**, and **strictly excluded** from **Standard Edition** (`ENABLE_RAR_SUPPORT=0`). |

---

## 2. Open Source Rights (GNU AGPLv3 — `AGPL-3.0-only`)

All original Compression Manager source code in **C++23** and **Qt 6.12.0** — including GUI layers (`InterfaceCore`, `GerenciamentoUI`), asynchronous engine orchestration (`MotoresCompressao`), translations (`language`), utilities (`utils`), test suite (`tests/`), and CMake scripts (`cmake/`) — is licensed exclusively under version 3 of the **GNU Affero General Public License (`AGPL-3.0-only`)**:

```text
Compression Manager — Multiformat File Archiver and Compression Suite
Copyright (c) 2025-2026 Fernando Nillsson Cidade

This program is free software: you can redistribute it and/or modify it under
the terms of the GNU Affero General Public License as published by the Free
Software Foundation, version 3 of the License (SPDX: AGPL-3.0-only).

This program is distributed in the hope that it will be useful, but WITHOUT ANY
WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR
A PARTICULAR PURPOSE. See the GNU Affero General Public License for more details.

You should have received a copy of the GNU Affero General Public License along
with this program. If not, see <https://www.gnu.org/licenses/>.
```

---

## 3. Separation Between Source Code, Documentation & Visual Identity (Guideline 3.1)

Pursuant to [`COPYRIGHT AND DISTINCTIVE SIGN NOTICE_en_US.txt`](../source/assets/COPYRIGHT/COPYRIGHT%20AND%20DISTINCTIVE%20SIGN%20NOTICE_en_US.txt) and GNU AGPLv3 Sections 2 and 7(e):

1. **Historical Irrevocability vs. Prospective Reservation:** Permissions already granted under GNU AGPLv3 over prior Git versions remain irrevocable under AGPLv3 Section 2. Prospectively, operational manuals (`docs/`, `MANUAL.md`), narrative history (`History_APP_*.txt`), institutional compliance texts in `source/assets/`, and visual identity assets (`Manager-BackUp.ico`, `docs/images/*`, distinctive sign `"COMPRESSION MANAGER"`) remain Copyright Fernando Nillsson Cidade, All Rights Reserved.
2. **Independent Forks & Builds:** Third-party developers creating forks from the `AGPL-3.0-only` codebase must replace the project's distinctive name/branding, visual assets, legal texts, and privacy policy with their own instruments and must not impersonate the author's official Microsoft Store package.
3. **External 7-Zip Process Aggregation (AGPLv3 Section 5):** Upstream `7z.dll` includes code under *GNU LGPL with unRAR restriction* (incompatible with single combined AGPLv3 work under Section 10). Therefore, Compression Manager invokes `7zG.exe` / `7z.exe` strictly as separate external processes via `QProcess` (*mere aggregation*, AGPLv3 Section 5), with zero in-memory linking.

---

## 4. Edition Segregation (Standard vs. Full) & Engine Licensing

1. **Standard Edition (`ENABLE_RAR_SUPPORT=OFF` / `0`) — SOLE Microsoft Store Edition:**
   - Supports open formats (**ZIP**, **7Z**, **TAR**, and **WIM**) plus multiformat extraction via external **7-Zip `26.06`** subprocesses (`7zG.exe`, `7z.exe`, `7z.dll`).
   - **Zero** **WinRAR** binaries, code paths, or trademarked icons. Transparently discloses `7z.dll` upstream licensing (GNU LGPL v2.1+, BSD-2-Clause, BSD-3-Clause, and Alexander Roshal's unRAR restriction), backed by a 3-year written LGPL v2.1+ source code offer.
2. **Full Edition (`ENABLE_RAR_SUPPORT=ON` / `1`) — Local / Personal Builds Only:**
   - Strictly intended for local personal builds by users holding their own legitimate **WinRAR** installation/license (`WinRAR.exe`).
   - **Never** published on the Microsoft Store and **never bundles `rarreg.key`** or extraneous WinRAR helper binaries (`*.chm`, shell extensions, uninstallers).

---

## 5. Microsoft Store MSIX Submission, Privacy & Support Checklist

This checklist maps the documentation aligned with [`library/AppxManifest.xml`](../library/AppxManifest.xml) and **Microsoft Store Policies v7.20**:

| Partner Center Field | Repository Reference / Status | Operational Notes |
|---|---|---|
| **MSIX Package Identity** | Configured in the official Store manifest (`x64`) | Declared in [`library/AppxManifest.xml`](../library/AppxManifest.xml) (package and publisher technical identifiers omitted from public docs for security). |
| **Published Edition** | **Standard Edition (`ENABLE_RAR_SUPPORT=0`)** | Official free distribution on the Microsoft Store (external 7-Zip `QProcess` only, zero WinRAR). |
| **Category (Required)** | Suggested: *Utilities & tools* | Configure under *Properties*. |
| **SALT Supersession (ADA Section 4.i)** | [Official EULA](../source/assets/EULA/EULA_en_US%20-%20Compression%20Manager.txt) | Expressly replaces Store SALT to guarantee compliance with LGPLv3 Section 4 (Qt6) and LGPL v2.1+ (7-Zip). |
| **Privacy Policy URL (Policy 10.5.1)** | [`docs/privacy-policy.md`](privacy-policy.md#enus) and [`Privacy_Policy_en_US.txt`](../source/assets/PRIVACY_POLICY/Privacy_Policy_en_US.txt) | Declares 100% offline operation, Microsoft non-coverage, and Store *Error Reporting Data* / *App Analytics* transparency (ADA Section 9.b). |
| **Website (Recommended)** | `https://github.com/fernandoncidade/Compression_Manager_cpp` | Points to the developer's repository/site. |
| **Customer Support (Recommended)** | `linceu_lighthouse@outlook.com` / GitHub Issues | **Microsoft does not provide customer support for this app**; voluntary best-effort support by the author. |
| **Restricted Capabilities (`runFullTrust`)** | Declared in [`library/AppxManifest.xml`](../library/AppxManifest.xml) | Required for native C++23 / Qt 6.12.0 desktop execution and local `7zG.exe`/`7z.exe` invocation. |
| **Clean Uninstall (Policy 10.2.7)** | Stated in `README.md`, `privacy-policy.md`, and `EULA` | Clean removal via Windows Settings / Start Menu without residual background services. |
| **Store Icons & Listings (`pt-BR` and `en-US`)** | Original generic format icons in [`source/assets/icones/`](../source/assets/icones) + screenshots in [`images/interfaces/`](../images/interfaces/en_US) | Zero third-party trademarked logos (Policy 11.2) and accurate **Standard Edition** description. |

### Ready-to-Paste Texts for Partner Center

- **Restricted Capability Justification (`runFullTrust` — Notes for Certification):**
  > *Compression Manager (Standard Edition) is a native Win32 C++23 / Qt 6.12.0 desktop file archiving, safe extraction, and checksum verification application using standard Windows file/folder pickers and local external QProcess execution of bundled 7-Zip tools on user-selected paths. It operates 100% offline with zero telemetry, zero background services, and zero network requests.*

- **Copyright & Distinctive Sign Info (`en-US`, max. 200 chars):**
  > `© 2025-2026 Fernando Nillsson Cidade. Source under GNU AGPLv3; Store binary under custom EULA (supersedes SALT). Qt 6 (LGPLv3 §4), 7-Zip (LGPLv2.1+/BSD).` *(150 chars)*

---

## 6. Commercial Licensing Clarification (CLC), Legal Safeguard & Venue ("AS IS")

- **Custom Commercial Licensing (CLC):** Organizations seeking a bespoke B2B proprietary exemption from GNU AGPLv3 copyleft obligations for original authored code may inquire via `linceu_lighthouse@outlook.com` (supported by the *Inbound Dual-License Grant* in [`CONTRIBUTING.md`](../CONTRIBUTING.md#enus) and excluding third-party dependencies such as Qt and 7-Zip).
- **Legal Safeguard & Venue (`EULA` Clauses 9–11):** Free auxiliary software provided **"AS IS"** to the maximum extent permitted under Brazilian Civil Code Art. 392 and GNU AGPLv3 Sections 15–16, expressly preserving liability for **willful misconduct ("dolo")**, mandatory consumer protections (**Brazilian CDC Arts. 14, 25, 46, 51, and 101, I — consumer's domicile venue**), and **EU Directive 2024/2853 Art. 15** where applicable.

</details>
