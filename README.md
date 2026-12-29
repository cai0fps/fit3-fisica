# Fit3 Física Suite — Apps Nativos (`.f3x`) para Samsung Galaxy Fit 3

Suíte completa de **Física** em C nativo (**`.f3x`**) para o **Samsung Galaxy Fit 3 (`SM-R390`)**, construída sobre o **[fit3-toolkit](https://github.com/yksen/fit3-toolkit)** (firmware **`R390XXU0AZA3`**). 100% offline, sem variáveis globais e sem `libc`/`libgcc`.

| Ícone | App | Arquivo | O que faz |
|---|---|---|---|
| ![FisicaBook](apps/fisica-book/icon.png) | **FisicaBook** | [`dist/fisica_book.f3x`](dist/fisica_book.f3x) | Formulário completo com **198 fórmulas** em **28 subtópicos** (Física 1, 2, 3, 4 e Moderna) |
| ![FisicaPro](apps/fisica-pro/icon.png) | **FisicaPro** | [`dist/fisica_pro.f3x`](dist/fisica_pro.f3x) | **6 laboratórios visuais animados** com ícones LVGL `40×40` embutidos |
| ![FisicaHub](apps/fisica-hub/icon.png) | **FisicaHub** | [`dist/fisica_hub.f3x`](dist/fisica_hub.f3x) | **16 calculadoras, conversores e cronômetros** de laboratório |

---

## 1. `FisicaBook` — Formulário Completo (198 Fórmulas)
Navegação em 3 níveis com ícones `36×36` por área e gesto *Voltar* em cada etapa:
- **Física 1 — Mecânica (45 fórmulas):** Cinemática, Mov. Circular, Dinâmica, Trabalho & Energia, Impulso & Momento, Gravitação & Estática.
- **Física 2 — Fluidos, Termo & Ondas (45 fórmulas):** Hidrostática, Hidrodinâmica, Termometria & Dilatação, Calorimetria & Gases, Termodinâmica, MHS & Ondas.
- **Física 3 — Eletromagnetismo (45 fórmulas):** Eletrostática, Trabalho & Campo, Circuitos / Ohm, Resistores & Capacitores, Magnetismo, Indução & CA.
- **Física 4 — Óptica & Ondas EM (30 fórmulas):** Espelhos / Gauss, Refração / Snell, Lentes Esféricas, Óptica Física (Young / Malus / Brewster), Ondas EM.
- **Física Moderna — Relatividade & Quântica (33 fórmulas):** Relatividade Especial, Fótons & Fotoelétrico, Quanta & Bohr, Radiação Térmica (Wien / Stefan), Física Nuclear.

## 2. `FisicaPro` — 6 Laboratórios Visuais Interativos
1. **Empuxo (Arquimedes):** tanque visual com superfície iluminada, cubo que flutua/afunda conforme `%` submersa e empuxo real atuante ($E = P$ flutuando, $E = E_{\max}$ submerso).
2. **Dilatação Térmica ($\Delta L = L_0 \cdot \alpha \cdot \Delta T$):** barra metálica com zona de expansão, régua graduada e medidor térmico.
3. **Refração (Lei de Snell):** traçado de raio entre *Ar, Água, Vidro e Diamante* com detecção visual de **Reflexão Total Interna**.
4. **Órbitas & Satélites (Kepler):** satélite orbitando a Terra ao vivo (*ISS, Hubble, LEO, MEO, GPS, GEO*) com velocidade orbital e período.
5. **Relatividade (Lorentz $\gamma$):** contração visual do comprimento na tela (`10% c` até `99% c`) + dilatação do tempo.
6. **Ondas & Decibéis (`dB`):** equalizador animado de 9 barras + atenuação pela distância (`-6 dB` ao dobrar).

## 3. `FisicaHub` — 16 Calculadoras & Utilitários de Lab
- **Menu 1/3:** `Temp C/F/K` (com leitura direta da temperatura interna da bateria), `Unidades` (Velocidade, Pressão, Energia), `Lab Timer` (Queda Livre + Pêndulo por toque), `Espectro nm` (`400–700 nm` com cor RGB565 real, THz e eV), `Constantes & Lei de Ohm`.
- **Menu 2/3:** `Trovão / Som` (`d = 343·t`), `Pêndulo Simples` (arco circular real com fio ancorado no pivô), `Resistor` (código de cores), `Energia Ec / Ep`, `Gravidade nos Planetas`, `Efeito Doppler`.
- **Menu 3/3:** `Lançamento Oblíquo` (parábola + alcance + $H_{\max}$), `Calorimetria`, `Óptica de Gauss`, `Gases Ideais (PV=nRT)`, `Resistores Série / Paralelo`.

---

## Compatibilidade & Instalação
- **Modelo:** Samsung Galaxy Fit 3 (`SM-R390`)
- **Firmware:** **`R390XXU0AZA3`** (requisito do `fit3-toolkit`)
- **Como instalar:**
  1. Baixe os arquivos `.f3x` na aba **[Releases](../../releases)** (ou na pasta [`dist/`](dist/)) e confira os hashes em [`dist/SHA256SUMS.txt`](dist/SHA256SUMS.txt).
  2. Copie para o seu celular Android e abra o app **`fit3-toolkit`** → aba **Apps** → instale cada `.f3x` via Bluetooth (~1 segundo por app).

## Como compilar do código-fonte
Requisitos: [yksen/fit3-toolkit](https://github.com/yksen/fit3-toolkit), `arm-none-eabi-gcc` e Python 3 (`numpy`, `Pillow`).

```bash
# FisicaBook
CPATH=apps/fisica-book python3 -I <fit3-toolkit>/src/f3x/build_f3x.py \
  apps/fisica-book/fisica_book.c dist/fisica_book.f3x --name "FisicaBook" --icon apps/fisica-book/icon.png

# FisicaPro
CPATH=apps/fisica-pro python3 -I <fit3-toolkit>/src/f3x/build_f3x.py \
  apps/fisica-pro/fisica_pro.c dist/fisica_pro.f3x --name "FisicaPro" --icon apps/fisica-pro/icon.png

# FisicaHub
python3 -I <fit3-toolkit>/src/f3x/build_f3x.py \
  apps/fisica-hub/fisica_hub.c dist/fisica_hub.f3x --name "FisicaHub" --icon apps/fisica-hub/icon.png
```

## Aviso & Licença
Projeto experimental e independente, sem vínculo com a Samsung. Apps `.f3x` executam código nativo sem *sandbox* — use por sua conta e risco. Licenciado sob **Apache License 2.0** ([`LICENSE`](LICENSE)).
