# Fit3 Física Suite — Apps Nativos (`.f3x`) para Samsung Galaxy Fit 3

Suíte completa de **Física** em C nativo (**`.f3x`**) para o **Samsung Galaxy Fit 3 (`SM-R390`)**, construída sobre o **[fit3-toolkit](https://github.com/yksen/fit3-toolkit)** (firmware **`R390XXU0AZA3`**). 100% offline, sem variáveis globais e sem `libc`/`libgcc`.

| Ícone | App | Arquivo | O que faz |
|---|---|---|---|
| ![FisicaBook](apps/fisica-book/icon.png) | **FisicaBook v2** | [`dist/fisica_book.f3x`](dist/fisica_book.f3x) | Formulário com **198 fórmulas** (notação matemática real + **resumo de aplicação** ao tocar em cada card!) |
| ![FisicaDia](apps/fisica-dia/icon.png) | **FisicaDia** | [`dist/fisica_dia.f3x`](dist/fisica_dia.f3x) | **80 fenômenos do dia a dia** explicados nas 5 Físicas (gelo boiar, geladeira, calor→frio, GPS/Einstein, arco-íris...) |
| ![FisicaPro](apps/fisica-pro/icon.png) | **FisicaPro** | [`dist/fisica_pro.f3x`](dist/fisica_pro.f3x) | **6 laboratórios visuais animados** com ícones LVGL `40×40` embutidos |
| ![FisicaHub](apps/fisica-hub/icon.png) | **FisicaHub** | [`dist/fisica_hub.f3x`](dist/fisica_hub.f3x) | **16 calculadoras, conversores e cronômetros** de laboratório |

---

## 1. `FisicaBook v2` — Formulário + Resumo de Aplicação (198 Fórmulas)
- Fonte LVGL própria baseada no **Roboto Medium (Apache-2.0)** com sobrescritos (`² ³ ⁴`), subscritos (`₀ ₁ ₂`), letras gregas (`Δ π λ ω θ ρ μ ε γ σ Φ`) e acentuação completa em português.
- Compressão **BPE** sem perdas e **auditoria automática de largura em pixels** para nenhuma fórmula quebrar linha.
- **Toque em qualquer fórmula** para abrir o resumo prático explicando **o que significa, variáveis e quando aplicar**!
- **5 áreas / 28 subtópicos:** Física 1 (Mecânica), Física 2 (Fluidos, Termo & Ondas), Física 3 (Eletromagnetismo), Física 4 (Óptica & EM) e Física Moderna (Relatividade & Quântica).

## 2. `FisicaDia` — Física no Dia a Dia (80 Fenômenos)
- **16 explicações em cada uma das 5 Físicas** (4 páginas por matéria), sempre acompanhadas da lei ou fórmula-chave no rodapé.
- Inclui: *Por que o gelo boia?*, *Como a geladeira funciona?*, *Por que o calor vai pro frio?*, *Navio de aço boia?*, *Canudinho puxa suco?*, *Eco vs Reverberação*, *Chuveiro elétrico*, *Carregador sem fio*, *Por que o céu é azul?*, *GPS usa Einstein!*, *Memória SSD (Efeito Túnel)*, *Trem Maglev* e muito mais.

## 3. `FisicaPro` — 6 Laboratórios Visuais Interativos
1. **Empuxo (Arquimedes)** — tanque visual + cubo flutuando/afundando + empuxo real atuante.
2. **Dilatação Térmica** — barra expansível + régua graduada + medidor térmico.
3. **Refração (Lei de Snell)** — traçado de raio + Reflexão Total Interna.
4. **Órbitas & Satélites (Kepler)** — satélite orbitando a Terra ao vivo (*ISS → GEO*).
5. **Relatividade (Lorentz $\gamma$)** — contração visual do comprimento + dilatação do tempo.
6. **Ondas & Decibéis (`dB`)** — equalizador animado de 9 barras + atenuação pela distância.

## 4. `FisicaHub` — 16 Calculadoras & Utilitários de Lab
- **Menu 1/3:** `Temp C/F/K` (lê temperatura interna da bateria), `Unidades`, `Lab Timer` (Queda Livre + Pêndulo), `Espectro nm`, `Constantes & Lei de Ohm`.
- **Menu 2/3:** `Trovão / Som`, `Pêndulo Simples` (arco circular real), `Resistor` (faixas de cor), `Energia Ec/Ep`, `Planetas`, `Doppler`.
- **Menu 3/3:** `Lançamento Oblíquo`, `Calorimetria`, `Óptica Gauss`, `Gases PV=nRT`, `Resistores Série/Paralelo`.

---

## Compatibilidade & Instalação
- **Modelo:** Samsung Galaxy Fit 3 (`SM-R390`) | **Firmware:** `R390XXU0AZA3` (`fit3-toolkit`)
- Baixe os `.f3x` em **[Releases](../../releases)** (ou [`dist/`](dist/)), copie para o Android e instale pelo app **`fit3-toolkit`** (aba **Apps**).

## Aviso & Licença
Projeto experimental e independente, sem vínculo com a Samsung. Apps `.f3x` executam código nativo sem *sandbox*. Licenciado sob **Apache License 2.0** ([`LICENSE`](LICENSE)).
