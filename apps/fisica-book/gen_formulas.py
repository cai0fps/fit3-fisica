# -*- coding: utf-8 -*-
import os, sys, re

sys.path.insert(0, r"C:\Users\caiok\.gemini\antigravity\scratch\fit3-battery-temp\toolkit\src\assets")
import mkfont

ROOT = r"C:\Users\caiok\.gemini\antigravity\scratch\fit3-fisica-book"
TTF  = os.path.join(ROOT, "Roboto-Medium.ttf")

# (branch_title, branch_sub, color_macro, icon_sym, [ (topic_name, [ (formula_name, equation, summary), ... ]) ])
DATA = [
    ("Física 1", "Mecânica", "C_F1", "ICO_F1", [
        ("Cinemática", [
            ("Velocidade Média", "vm = ΔS / Δt",
             "Razão entre deslocamento (ΔS) e intervalo de tempo (Δt). Em m/s para km/h: multiplique por 3,6."),
            ("Aceleração Média", "am = Δv / Δt",
             "Mede a taxa de variação da velocidade (Δv) no tempo (Δt). Unidade SI: m/s²."),
            ("Função Horária MRU", "S = S₀ + v · t",
             "Posição (S) em movimento uniforme (velocidade constante v e aceleração zero)."),
            ("Velocidade no MRUV", "v = v₀ + a · t",
             "Acha a velocidade final (v) com aceleração constante (a) após o tempo (t)."),
            ("Posição no MRUV", "ΔS = v₀·t + a·t²/2",
             "Deslocamento no MRUV quando você conhece tempo (t), velocidade inicial (v₀) e aceleração (a)."),
            ("Eq. de Torricelli", "v² = v₀² + 2·a·ΔS",
             "Usa no MRUV quando o problema NÃO informa o tempo (t). Liga v, v₀, a e ΔS."),
            ("Queda Livre", "h = g · t² / 2",
             "Caso do MRUV solto do repouso (v₀ = 0) no vácuo sob gravidade g ≈ 9,8 m/s²."),
            ("Alcance Oblíquo", "A = v₀²·sen(2θ) / g",
             "Distância horizontal máxima num lançamento oblíquo no mesmo nível. Máximo em θ = 45°."),
            ("Altura Máxima", "H = (v₀·senθ)² / 2g",
             "Ponto mais alto atingido no lançamento oblíquo (onde vy zera)."),
        ]),
        ("Mov. Circular", [
            ("Período e Freq.", "T = 1 / f",
             "Período T (s) é o tempo de 1 volta; frequência f (Hz) é o número de voltas por segundo."),
            ("Veloc. Angular", "ω = 2π · f = 2π / T",
             "Rapidez de giro em rad/s. Independe do raio em pontos do mesmo disco rígido."),
            ("Linear e Angular", "v = ω · R",
             "Converte velocidade angular (ω) em escalar tangencial (v) para um raio R."),
            ("Acel. Centrípeta", "acp = v² / R",
             "Aponta para o centro da curva; muda a direção da velocidade sem alterar seu módulo."),
            ("Acel. Cp Angular", "acp = ω² · R",
             "Forma da aceleração centrípeta útil quando você já tem a rotação ω (rad/s)."),
            ("Força Centrípeta", "Fcp = m · v² / R",
             "Resultante das forças que apontam para o centro de uma trajetória curva."),
        ]),
        ("Dinâmica", [
            ("2ª Lei de Newton", "Fr = m · a",
             "A força resultante (Fr) produz aceleração (a) proporcional e de mesmo sentido na massa (m)."),
            ("Força Peso", "P = m · g",
             "Atração gravitacional sobre a massa m (kg) num local de gravidade g (m/s²)."),
            ("Força de Atrito", "Fat = μ · N",
             "Opõe-se ao deslizamento. Usa μe (estático máximo) parado e μc (cinético) escorregando."),
            ("Lei de Hooke", "Fel = k · x",
             "Força restauradora de mola com constante k (N/m) deformada de x (m)."),
            ("Plano Inclinado Px", "Px = P · sen(θ)",
             "Componente do peso paralela à rampa que puxa o bloco rampa abaixo."),
            ("Plano Inclinado Py", "Py = P · cos(θ)",
             "Componente do peso perpendicular à rampa; equilibra a normal N = P·cos(θ)."),
        ]),
        ("Trab. & Energia", [
            ("Trabalho de Força", "W = F·d · cos(θ)",
             "Energia transferida por força constante F ao longo de d. Se θ = 90°, W = 0."),
            ("Trabalho do Peso", "Wp = ± m · g · h",
             "Independe da trajetória: positivo na descida e negativo na subida de desnível h."),
            ("Potência Média", "Pot = W / Δt",
             "Rapidez com que o trabalho W (ou energia) é realizado em Watts (J/s)."),
            ("Pot. Instantânea", "Pot = F · v",
             "Potência desenvolvida por uma força F alinhada à velocidade v num instante."),
            ("Energia Cinética", "Ec = m · v² / 2",
             "Energia associada ao movimento de um corpo de massa m com velocidade v."),
            ("Teor. En. Cinética", "Wres = Ec₂ - Ec₁",
             "O trabalho da força resultante equivale à variação da energia cinética."),
            ("En. Pot. Gravit.", "Epg = m · g · h",
             "Energia armazenada pela altura h em relação a um nível de referência."),
            ("En. Pot. Elástica", "Epe = k · x² / 2",
             "Energia acumulada numa mola (constante k) comprimida ou esticada de x."),
            ("Rendimento", "η = Pútil / Ptotal",
             "Fração adimensional (0 a 1 ou %) da potência total aproveitada de fato."),
        ]),
        ("Impulso & Mom.", [
            ("Quant. Movimento", "Q = m · v",
             "Momento linear vetorial (kg·m/s), de mesma direção e sentido da velocidade v."),
            ("Impulso de Força", "I = F · Δt",
             "Efeito acumulado de uma força F atuando por Δt (ou área do gráfico F × t)."),
            ("Teor. do Impulso", "Ires = Qf - Qi",
             "O impulso resultante sobre o corpo mede a variação da sua quantidade de movimento."),
            ("Conservação de Q", "Qantes = Qdepois",
             "Em sistemas isolados (colisões/explosões sem forças externas), o Q total se conserva."),
            ("Coef. Restituição", "e = vaf / vap",
             "Razão entre velocidades relativas de afastamento e aproximação: e=1 elástica, e=0 inelástica."),
            ("Centro de Massa", "Xcm = Σ(m·x) / M",
             "Média das posições ponderada pelas massas individuais (M = massa total)."),
        ]),
        ("Gravit. & Est.", [
            ("Torque / Momento", "M = F · d · sen(θ)",
             "Capacidade da força F girar um corpo em torno de um eixo a distância d."),
            ("Equil. Estático", "ΣF = 0  e  ΣM = 0",
             "Condições para um corpo extenso não transladar (ΣF=0) nem girar (ΣM=0)."),
            ("Gravit. Universal", "F = G·M·m / r²",
             "Atração entre massas M e m separadas centro a centro por r (G = 6,67e-11)."),
            ("Campo Gravitac.", "g = G · M / r²",
             "Aceleração da gravidade gerada pelo astro de massa M a distância r do centro."),
            ("Veloc. Orbital", "vo = √(G·M / r)",
             "Velocidade para manter órbita circular de raio r em torno da massa central M."),
            ("Veloc. de Escape", "ve = √(2·G·M / R)",
             "Velocidade mínima na superfície (raio R) para escapar da gravidade de M (= √2·vo)."),
            ("2ª Lei de Kepler", "ΔA / Δt = const.",
             "A linha planeta-Sol varre áreas iguais em tempos iguais (mais rápido no periélio)."),
            ("3ª Lei de Kepler", "T² / r³ = const.",
             "Para órbitas ao redor do mesmo astro central, T² é proporcional ao cubo do raio médio r."),
            ("En. Pot. Gravit.", "Ep = -G·M·m / r",
             "Energia potencial gravitacional geral com referência zero no infinito."),
        ]),
    ]),

    ("Física 2", "Termo/Ondas", "C_F2", "ICO_F2", [
        ("Hidrostática", [
            ("Densidade", "ρ = m / V",
             "Razão entre massa m e volume V (água = 1 g/cm³ = 1000 kg/m³)."),
            ("Pressão", "p = F / A",
             "Força perpendicular distribuída pela área A. No SI: Pascal (1 Pa = 1 N/m²)."),
            ("Lei de Stevin", "Δp = ρ · g · h",
             "Diferença de pressão entre dois pontos separados pelo desnível vertical h num líquido."),
            ("Pressão Absoluta", "p = p₀ + ρ · g · h",
             "Soma da pressão atmosférica na superfície (p₀) com a coluna de líquido (ρ·g·h)."),
            ("Princ. de Pascal", "F₁ / A₁ = F₂ / A₂",
             "Prensa hidráulica: o acréscimo de pressão transmite-se integralmente e multiplica a força."),
            ("Empuxo Arquimedes", "E = ρlíq · Vsub · g",
             "Força vertical para cima igual ao peso do fluido deslocado pelo volume submerso."),
        ]),
        ("Hidrodinâmica", [
            ("Vazão Volumétrica", "Z = V / Δt = A · v",
             "Volume de fluido que atravessa a seção de área A com velocidade v por segundo (m³/s)."),
            ("Eq. Continuidade", "A₁ · v₁ = A₂ · v₂",
             "Em fluido incompressível, estreitar o tubo (menor A) aumenta a velocidade (maior v)."),
            ("Eq. de Bernoulli", "p + ρgh + ρv²/2 = k",
             "Conservação de energia no fluido ideal: onde a velocidade sobe, a pressão cai."),
        ]),
        ("Termo & Dilat.", [
            ("Celsius-Fahrenh.", "C / 5 = (F - 32) / 9",
             "Converte temperaturas pontuais entre graus Celsius (°C) e Fahrenheit (°F)."),
            ("Escala Kelvin", "T(K) = T(°C) + 273",
             "Temperatura absoluta exigida em leis dos gases e termodinâmica (zero absoluto = 0 K)."),
            ("Variação Kelvin", "ΔT(K) = ΔT(°C)",
             "Para variações de temperatura, 1 K tem exatamente o mesmo tamanho de 1 °C."),
            ("Dilatação Linear", "ΔL = L₀ · α · ΔT",
             "Aumento do comprimento inicial L₀ aquecido de ΔT (α = coef. de dilatação linear)."),
            ("Dilat. Superficial", "ΔA = A₀ · β · ΔT",
             "Expansão de placas e furos com área inicial A₀, onde β = 2·α."),
            ("Dilat. Volumétrica", "ΔV = V₀ · γ · ΔT",
             "Expansão em 3 dimensões de sólidos ou líquidos com volume V₀, onde γ = 3·α."),
            ("Relação Coefic.", "α / 1 = β / 2 = γ / 3",
             "Proporção direta entre os coeficientes linear (α), superficial (β) e volumétrico (γ)."),
            ("Dilat. Líquidos", "ΔVreal = ΔVap + ΔVfr",
             "Dilatação real do líquido soma o volume extravasado (aparente) mais a dilatação do frasco."),
            ("Comprim. Final", "L = L₀ · (1 + α·ΔT)",
             "Calcula direto o tamanho final L da barra após variação térmica ΔT."),
        ]),
        ("Calor & Gases", [
            ("Calor Sensível", "Q = m · c · ΔT",
             "Calor que altera a temperatura ΔT sem mudar de fase (c = calor específico)."),
            ("Capac. Térmica", "C = Q / ΔT = m · c",
             "Calor necessário para variar em 1 °C todo o corpo de massa m."),
            ("Calor Latente", "Q = m · L",
             "Calor trocado durante mudança de estado físico a temperatura constante."),
            ("Trocas de Calor", "ΣQcedido + ΣQrec = 0",
             "Em sistema termicamente isolado, a soma algébrica dos calores trocados é nula."),
            ("Fluxo de Fourier", "Φ = k · A · ΔT / e",
             "Taxa de condução térmica (W) através de parede de área A, espessura e e condutividade k."),
            ("Lei Geral Gases", "p₁·V₁/T₁ = p₂·V₂/T₂",
             "Compara dois estados de uma quantidade fixa de gás ideal (sempre com T em Kelvin!)."),
            ("Eq. de Clapeyron", "p · V = n · R · T",
             "Estado de n mols de gás ideal (R = 8,31 J/mol·K no SI ou 0,082 atm·L/mol·K)."),
            ("En. Interna Gás", "U = (3/2) · n · R · T",
             "Energia térmica interna de gás ideal monoatômico — depende exclusivamente de T (K)."),
            ("Veloc. RMS Gás", "vrms = √(3·R·T / M)",
             "Velocidade quadrática média das moléculas de massa molar M (em kg/mol) a T (K)."),
        ]),
        ("Termodinâmica", [
            ("Trab. Isobárico", "W = p · ΔV",
             "Trabalho de gás a pressão constante p: expansão (ΔV>0 => W>0), compressão (W<0)."),
            ("1ª Lei da Termo", "ΔU = Q - W",
             "Conservação de energia: variação da energia interna é o calor recebido menos o trabalho feito."),
            ("Transf. Isotérmica", "ΔT = 0  =>  Q = W",
             "Temperatura constante em gás ideal mantém ΔU = 0; todo calor recebido vira trabalho."),
            ("Transf. Adiabática", "Q = 0  =>  ΔU = -W",
             "Sem troca de calor com o meio (rápida ou isolada); expansão esfria o gás."),
            ("Balanço Máquina", "Qq = W + Qf",
             "O calor retirado da fonte quente divide-se em trabalho útil W e rejeito à fonte fria Qf."),
            ("Rend. Máquina", "η = W / Qq = 1 - Qf/Qq",
             "Eficiência de máquina térmica real (nunca chega a 100% pela 2ª Lei)."),
            ("Ciclo de Carnot", "ηmáx = 1 - Tf / Tq",
             "Maior rendimento teórico possível operando entre Tf e Tq (ambas em Kelvin!)."),
            ("COP Refrigerador", "COP = Qf / W",
             "Eficiência de geladeira/ar-condicionado: calor retirado do frio por trabalho gasto."),
            ("Var. de Entropia", "ΔS = Q / T",
             "Variação de entropia em processo reversível isotérmico à temperatura absoluta T (K)."),
        ]),
        ("MHS & Ondas", [
            ("Posição no MHS", "x = A·cos(ω·t + φ₀)",
             "Elongação x no tempo para oscilação harmônica de amplitude A e fase inicial φ₀."),
            ("Veloc. Máx. MHS", "vmáx = ω · A",
             "Atingida ao passar pelo ponto de equilíbrio central (x = 0)."),
            ("Acel. Máx. MHS", "amáx = ω² · A",
             "Atingida nas extremidades da oscilação (x = ±A), onde a velocidade zera."),
            ("Período Massa-Mola", "T = 2π · √(m / k)",
             "Tempo de oscilação da mola: independe da amplitude e da gravidade local!"),
            ("Período Pêndulo", "T = 2π · √(L / g)",
             "Pêndulo simples para pequenos ângulos: depende só do comprimento L e de g (não da massa!)."),
            ("Eq. Fund. da Onda", "v = λ · f",
             "A velocidade v depende do meio; a frequência f depende só da fonte; λ ajusta-se."),
            ("Corda de Taylor", "v = √(F / μ)",
             "Velocidade de onda transversal em corda sob tração F e densidade linear μ = m/L."),
            ("Nível Sonoro (dB)", "β = 10 · log(I / I₀)",
             "Escala logarítmica em decibéis (limiar auditivo I₀ = 10⁻¹² W/m²; +10 dB = 10× intensidade)."),
            ("Efeito Doppler", "f' = f·(v ± vo)/(v ± vf)",
             "Frequência aparente f': sinais de cima aproximam (aumenta f'), sinais de baixo afastam."),
        ]),
    ]),

    ("Física 3", "Eletromag.", "C_F3", "ICO_F3", [
        ("Eletrostática", [
            ("Carga Elétrica", "Q = n · e",
             "Carga quantizada em múltiplos inteiros da carga elementar e = 1,6×10⁻¹⁹ C."),
            ("Lei de Coulomb", "F = k·|q₁·q₂| / d²",
             "Força elétrica entre cargas puntiformes a distância d (no vácuo k₀ = 9×10⁹ N·m²/C²)."),
            ("Campo Elétrico", "E = F / |q|",
             "Intensidade do campo (N/C ou V/m) sentida por carga de prova q colocada no ponto."),
            ("Campo Puntiforme", "E = k · |Q| / d²",
             "Campo gerado por carga fixa Q: afasta-se se Q > 0 e aponta para Q se Q < 0."),
            ("En. Pot. Elétrica", "Epe = k · Q · q / d",
             "Energia armazenada pelo par de cargas (Q, q) conservando os sinais de cada carga."),
            ("Potencial Elétrico", "V = k · Q / d",
             "Grandeza escalar em Volts (J/C) a distância d de Q (conserva o sinal de Q; soma algébrica)."),
        ]),
        ("Trab. & Campo", [
            ("Trabalho Elétrico", "Wab = q · (Va - Vb)",
             "Trabalho da força elétrica para levar carga q do potencial Va até Vb (independe do caminho)."),
            ("Campo Uniforme", "E · d = U",
             "Liga campo uniforme E (entre placas paralelas), distância d ao longo das linhas e ddp U."),
            ("Força no C.E.U.", "F = |q| · E",
             "Força elétrica constante que acelera partículas carregadas em campo uniforme."),
        ]),
        ("Circuitos/Ohm", [
            ("Corrente Elétrica", "i = ΔQ / Δt",
             "Fluxo de carga ΔQ que atravessa a seção do condutor por segundo, em Ampères (C/s)."),
            ("1ª Lei de Ohm", "U = R · i",
             "Para resistor ôhmico, a tensão U (V) é proporcional à corrente i (A) com R constante (Ω)."),
            ("2ª Lei de Ohm", "R = ρ · L / A",
             "Resistência de fio de resistividade ρ, comprimento L e área transversal A."),
            ("Potência Elétrica", "P = U · i = R · i²",
             "Potência dissipada ou consumida em Watts; R·i² é ideal para elementos em série."),
            ("Potência com U e R", "P = U² / R",
             "Ideal para comparar lâmpadas/resistores ligados em paralelo (mesma tensão U)."),
            ("Energia Consumida", "E = P · Δt",
             "Consumo elétrico: P em kW e Δt em horas resulta direto em kWh na conta de luz."),
            ("Eq. do Gerador", "U = E - r · i",
             "Tensão entregue por bateria real de fem E descontando a queda interna r·i."),
            ("Eq. do Receptor", "U = E' + r' · i",
             "Tensão exigida por motor/bateria em carga (fcem E' mais perda interna r'·i)."),
            ("Lei de Pouillet", "i = (ΣE - ΣE') / ΣR",
             "Corrente em malha simples somando geradores, subtraindo receptores e dividindo por R total."),
        ]),
        ("Res. & Capac.", [
            ("Resist. em Série", "Req = R₁ + R₂ + ...",
             "Mesma corrente i passa por todos; a tensão total se divide proporcionalmente aos R."),
            ("2 Res. Paralelo", "Req = R₁·R₂ / (R₁+R₂)",
             "Mesma tensão U em ambos; produto pela soma dá a resistência equivalente (menor que o menor R)."),
            ("Capacitância", "C = Q / U",
             "Carga armazenada por Volt aplicado, medida em Farads (F)."),
            ("Cap. Placas Paral.", "C = ε · A / d",
             "Capacitância geométrica: cresce com a área A e o dielétrico ε, e aumenta ao aproximar d."),
            ("Energia Capacitor", "E = C · U² / 2",
             "Energia eletrostática guardada no capacitor (também vale Q·U/2 ou Q²/2C)."),
            ("Cap. em Paralelo", "Ceq = C₁ + C₂",
             "Em paralelo os capacitores somam direto suas capacitâncias sob a mesma ddp U."),
            ("Cap. em Série", "1/Ceq = 1/C₁ + 1/C₂",
             "Em série todos acumulam a mesma carga Q e dividem a tensão total."),
            ("Const. Tempo RC", "τ = R · C",
             "Tempo em segundos para o capacitor carregar ~63% (carga completa em ~5·τ)."),
            ("Leis de Kirchhoff", "Σi = 0  e  ΣU = 0",
             "Lei dos Nós (conservação de carga) e Lei das Malhas (conservação de energia)."),
        ]),
        ("Magnetismo", [
            ("Força Mag. Carga", "Fm = |q|·v·B·sen(θ)",
             "Força sobre carga em movimento (regra da mão esquerda/direita). Não realiza trabalho!"),
            ("Raio Ciclotrônico", "R = m · v / (|q|·B)",
             "Raio da órbita circular quando a carga entra perpendicular (θ=90°) em campo uniforme B."),
            ("Período no Campo B", "T = 2π · m / (|q|·B)",
             "Tempo de 1 volta da carga no campo magnético: independe da velocidade v e do raio R!"),
            ("Força Mag. em Fio", "Fm = B · i · L · senθ",
             "Força sobre fio reto de comprimento L percorrido por corrente i imerso no campo B."),
            ("Campo de Fio Reto", "B = μ₀·i / (2·π·r)",
             "Campo magnético circular (regra da mão direita) a distância r de fio longo."),
            ("Campo na Espira", "B = μ₀ · i / (2 · R)",
             "Intensidade do campo B bem no centro de uma espira circular de raio R."),
            ("Campo Solenoide", "B = μ₀ · (N/L) · i",
             "Campo uniforme no interior de bobina longa com N espiras ao longo de L."),
            ("Força 2 Fios Par.", "F/L = μ₀·i₁·i₂/(2πd)",
             "Correntes de mesmo sentido se atraem; correntes opostas se repelem!"),
            ("Lei de Ampère", "Σ(B·Δl) = μ₀ · i",
             "Relaciona a circulação do campo magnético em caminho fechado à corrente enlaçada."),
        ]),
        ("Indução & CA", [
            ("Fluxo Magnético", "Φ = B · A · cos(θ)",
             "Linhas de campo B atravessando área A (θ é o ângulo entre B e a normal da espira!)."),
            ("Lei de Faraday", "ε = -N · ΔΦ / Δt",
             "Variação do fluxo magnético induz fem ε; sinal (-) indica oposição (Lei de Lenz)."),
            ("Fem Barra Móvel", "ε = B · L · v",
             "Tensão induzida nos terminais de haste condutora L deslizando perpendicular a B."),
            ("Auto-Indução", "ε = -L · Δi / Δt",
             "O indutor L opõe-se a variações bruscas da própria corrente elétrica."),
            ("En. no Indutor", "E = L · i² / 2",
             "Energia armazenada no campo magnético de bobina de indutância L (Henrys)."),
            ("Transformador", "U₁ / U₂ = N₁ / N₂",
             "Funciona só em corrente alternada (CA)! No ideal, U₁·i₁ = U₂·i₂."),
            ("Valor Eficaz RMS", "Urms = Umáx / √2",
             "Tensão contínua equivalente que dissipa a mesma potência média da CA senoidal."),
            ("Reatância Capac.", "Xc = 1 / (2·π·f·C)",
             "Oposição do capacitor à CA: bloqueia baixas frequências e deixa passar altas."),
            ("Reatância Indut.", "XL = 2 · π · f · L",
             "Oposição do indutor à CA: cresce com a frequência f (bloqueia altas frequências)."),
        ]),
    ]),

    ("Física 4", "Óptica / EM", "C_F4", "ICO_F4", [
        ("Espelhos", [
            ("Foco do Espelho", "f = R / 2",
             "Distância focal é metade do raio: f > 0 no côncavo e f < 0 no convexo."),
            ("Eq. de Gauss", "1/f = 1/p + 1/p'",
             "Liga foco f, distância do objeto p e imagem p' (p' > 0 real na frente; p' < 0 virtual atrás)."),
            ("Aumento Linear", "A = i / o = -p' / p",
             "A > 0 indica imagem direita (virtual); A < 0 indica imagem invertida (real)."),
            ("Aumento com Foco", "A = f / (f - p)",
             "Atalho ótimo para achar o aumento direto sem precisar calcular p' antes."),
            ("2 Esp. Planos", "N = (360° / α) - 1",
             "Número de imagens entre dois espelhos planos em ângulo α (se 360/α for ímpar, objeto na bissetriz)."),
            ("Translação Esp.", "dim = 2 · desp",
             "Se o espelho plano afasta d do objeto fixo, a imagem afasta 2·d."),
        ]),
        ("Refração", [
            ("Índice Refração", "n = c / v",
             "Razão entre a luz no vácuo (c = 3×10⁸ m/s) e no meio (sempre n ≥ 1; maior n = mais lento)."),
            ("Lei de Snell", "n₁·senθ₁ = n₂·senθ₂",
             "Ângulos sempre medidos até a NORMAL! Passando para n maior, o raio aproxima da normal."),
            ("Ângulo Limite", "sen(L) = nmenor/nmaior",
             "Acima de L (indo do meio mais refringente para o menos), ocorre Reflexão Total Interna."),
            ("Dioptro Plano", "p' / p = nobs / nobj",
             "Profundidade aparente (ex.: peixe na água parece mais raso visto do ar)."),
            ("Desvio no Prisma", "Δ = i₁ + i₂ - A",
             "Desvio angular total sofrido pelo raio ao atravessar prisma de abertura A."),
            ("Ângulo do Prisma", "A = r₁ + r₂",
             "Soma dos ângulos internos de refração nas duas faces do prisma óptico."),
        ]),
        ("Lentes", [
            ("Vergência (Grau)", "V = 1 / f",
             "Medida em dioptrias (di = m⁻¹), exigindo f em metros! Convergente V>0 (hipermetropia), V<0 (miopia)."),
            ("Eq. de Halley", "V = (nrel-1)(1/R₁+1/R₂)",
             "Equação dos fabricantes: R > 0 face convexa, R < 0 face côncava, nrel = nlente/nmeio."),
            ("Lentes Justapostas", "Veq = V₁ + V₂",
             "Duas lentes delgadas encostadas equivalem a uma única lente com a soma das vergências."),
            ("Aumento da Lupa", "G = 1 + 0,25 / f",
             "Ganho angular máximo para olho normal (ponto próximo 25 cm = 0,25 m) com f em metros."),
            ("Microscópio Comp.", "A = Aobj · Aoc",
             "Aumento total é o produto da ampliação da objetiva (real/invertida) pela ocular (lupa)."),
            ("Luneta Astronôm.", "G = fobj / foc",
             "Aumento angular de telescópio afocal (comprimento do tubo L = fobj + foc)."),
        ]),
        ("Óptica Física", [
            ("Fenda Dupla Young", "Δy = λ · D / d",
             "Espaçamento entre franjas claras no anteparo a distância D, com fendas separadas por d."),
            ("Máx. Interferência", "d · sen(θ) = m · λ",
             "Interferência construtiva (franja brilhante) para diferença de caminho inteira (m = 0,1,2...)."),
            ("Mín. Interferência", "d·senθ = (m+½)·λ",
             "Interferência destrutiva (franja escura) quando ondas chegam em oposição de fase."),
            ("Mín. Difração", "a · sen(θ) = m · λ",
             "Posição dos mínimos escuros produzidos por fenda única de largura a (m = 1,2,3...)."),
            ("Lei de Malus", "I = I₀ · cos²(θ)",
             "Intensidade de luz já polarizada após atravessar analisador girado de θ."),
            ("Âng. de Brewster", "tg(θB) = n₂ / n₁",
             "Ângulo de incidência em que o raio refletido sai 100% polarizado (faz 90° com o refratado)."),
        ]),
        ("Ondas EM", [
            ("Luz no Vácuo", "c = 1 / √(μ₀·ε₀)",
             "Maxwell mostrou que a luz é onda EM viajando a c ≈ 3×10⁸ m/s no vácuo."),
            ("Relação E e B", "E = c · B",
             "Em onda eletromagnética no vácuo, E e B oscilam em fase e perpendiculares entre si."),
            ("Pressão Radiação", "Pr = I / c",
             "Pressão exercida por luz totalmente absorvida (dobra para 2·I/c em espelho perfeito)."),
            ("Dens. En. Elétrica", "uE = ε₀ · E² / 2",
             "Energia por m³ contida no campo elétrico da onda (igual à magnética uB)."),
            ("Dens. En. Magnét.", "uB = B² / (2 · μ₀)",
             "Energia por m³ contida no campo magnético da onda eletromagnética."),
            ("Intensid. Média", "I = Emáx·Bmáx / 2μ₀",
             "Potência média por área (W/m²) transportada pela onda eletromagnética (vetor de Poynting)."),
        ]),
    ]),

    ("Moderna", "Relat/Quant", "C_FM", "ICO_FM", [
        ("Relatividade", [
            ("Fator Lorentz γ", "γ = 1 / √(1 - v²/c²)",
             "Sempre γ ≥ 1; cresce rápido perto da velocidade da luz c (em 0,8c vale 1,67; em 0,99c vale 7,09)."),
            ("Dilatação Tempo", "Δt = γ · Δt₀",
             "Relógio em movimento marca tempo próprio menor (Δt₀) que o medido pelo observador externo (Δt)."),
            ("Contração Espaço", "L = L₀ / γ",
             "O comprimento encolhe apenas na direção paralela ao movimento relativo (L < L₀)."),
            ("Adição Relativ.", "u = (v+u')/(1+vu'/c²)",
             "Soma relativística de velocidades: garante que nenhum resultado ultrapasse c."),
            ("Momento Relativ.", "p = γ · m · v",
             "Quantidade de movimento relativística; tende ao infinito conforme v se aproxima de c."),
            ("Energia Repouso", "E₀ = m · c²",
             "Equivalência massa-energia de Einstein para uma partícula parada de massa m."),
            ("Energia Total", "E = γ · m · c²",
             "Soma da energia de repouso (E₀) com a energia cinética relativística."),
            ("En. Cinética Rel.", "Ec = (γ - 1)·m·c²",
             "Diferença entre energia total e de repouso (reduz-se a m·v²/2 para v << c)."),
            ("Relação E - p", "E² = (p·c)² + E₀²",
             "Vale inclusive para partículas sem massa como o fóton (E₀ = 0 => E = p·c)."),
        ]),
        ("Fótons & Luz", [
            ("Energia do Fóton", "E = h·f = h·c / λ",
             "Pacote quântico de luz (h = 6,63×10⁻³⁴ J·s ou 4,14×10⁻¹⁵ eV·s)."),
            ("Atalho eV e nm", "E(eV) ≈ 1240 / λ(nm)",
             "Converte direto comprimento de onda em nanômetros para energia do fóton em elétron-volts!"),
            ("Momento do Fóton", "p = h / λ = E / c",
             "Mesmo sem massa de repouso, o fóton transporta momento linear e exerce pressão."),
            ("Ef. Fotoelétrico", "Ecmáx = h·f - Φ",
             "Luz arranca elétrons se h·f superar a função trabalho Φ; aumentar intensidade só gera MAIS elétrons."),
            ("Função Trabalho", "Φ = h · f₀",
             "Energia mínima do metal; abaixo da frequência de corte f₀ nenhum elétron é emitido."),
            ("Potencial Corte", "e · V₀ = Ecmáx",
             "Tensão reversa V₀ capaz de frear até os fotoelétrons mais rápidos."),
        ]),
        ("Quanta & Bohr", [
            ("Onda De Broglie", "λ = h / (m · v)",
             "Dualidade onda-partícula: toda matéria com momento p = m·v possui comprimento de onda associado."),
            ("Incerteza x - p", "Δx · Δp ≥ h / (4π)",
             "Heisenberg: impossível conhecer posição e momento simultaneamente com precisão arbitrária."),
            ("Incerteza E - t", "ΔE · Δt ≥ h / (4π)",
             "Estados de vida curta (pequeno Δt) apresentam maior largura/incerteza de energia (ΔE)."),
            ("Mom. Ang. Bohr", "L = n · h / (2π)",
             "Quantização do momento angular orbital do elétron (n = 1, 2, 3...)."),
            ("Raio de Bohr", "rn = n² · 0,529 Å",
             "Raio permitido da órbita n no átomo de hidrogênio (1 Å = 10⁻¹⁰ m)."),
            ("Níveis Hidrogênio", "En = -13,6 / n² eV",
             "Energia dos estados estacionários do hidrogênio (ionização a partir de n=1 exige +13,6 eV)."),
            ("Salto Quântico", "h·f = |Ef - Ei|",
             "Descer de nível emite fóton; subir exige absorver fóton com a diferença exata de energia."),
            ("Fórmula Rydberg", "1/λ = R(1/nf²-1/ni²)",
             "Comprimentos de onda espectrais do H (R = 1,097×10⁷ m⁻¹: Lyman nf=1, Balmer nf=2)."),
            ("Efeito Compton", "Δλ = (h/mc)(1-cosθ)",
             "Espalhamento de raio-X por elétron aumenta λ do fóton, provando colisão corpuscular."),
        ]),
        ("Radiação Térm.", [
            ("Lei de Wien", "λmáx · T = 2,9×10⁻³",
             "Quanto mais quente o corpo (T em K), menor o λ do pico de emissão (vermelho -> branco -> azul)."),
            ("Stefan-Boltzmann", "I = σ · T⁴",
             "Intensidade irradiada por corpo negro cresce com a 4ª potência de T (σ = 5,67×10⁻⁸)."),
            ("Potência Irrad.", "P = e · σ · A · T⁴",
             "Potência térmica total emitida por área A e emissividade e (0 a 1)."),
        ]),
        ("Fís. Nuclear", [
            ("Número de Massa", "A = Z + N",
             "Soma de prótons (número atômico Z) e nêutrons (N) no núcleo."),
            ("Lei Decaimento", "N = N₀ / 2^(t / T)",
             "Quantidade restante após tempo t para amostra com meia-vida T (a cada T, cai pela metade)."),
            ("Const. Decaimento", "T = ln(2) / λ ≈ 0,693/λ",
             "Relaciona meia-vida T à constante radioativa λ."),
            ("Atividade Radio.", "A = λ · N",
             "Taxa de desintegrações por segundo em Becquerels (1 Bq = 1 decaimento/s)."),
            ("Defeito de Massa", "ΔE = Δm · c²",
             "A diferença de massa na fusão ou fissão nuclear converte-se em imensa energia liberada."),
            ("Unid. Atômica u", "1 u ≈ 931,5 MeV/c²",
             "Conversão direta de 1 unidade de massa atômica em energia nuclear (MeV)."),
        ]),
    ]),
]

# 1. Collect exact character sets used in UI + formulas + summaries so fonts stay tiny!
chars_eq = set(" ")
chars_desc = set("Formulário Física1234567890/<>AntPróxTópicosVoltar·()t ")

for bt, bs, _, _, topics in DATA:
    chars_desc.update(bt); chars_desc.update(bs)
    for tn, flist in topics:
        chars_desc.update(tn)
        for fn, fe, fd in flist:
            chars_eq.update(fe)
            chars_desc.update(fn); chars_desc.update(fe); chars_desc.update(fd)

# Generate minimal Apache-2.0 Roboto-Medium LVGL fonts (EQ21 for equations/titles, DESC16 for summaries/long eqs)
def build_minimal_font(px, name, char_set):
    cps = sorted({0x20} | {ord(c) for c in char_set if ord(c) >= 0x20})
    mkfont.POLISH = ""
    orig_charset = mkfont.charset
    mkfont.charset = lambda extra="", polish=False: cps
    try:
        out_h = os.path.join(ROOT, f"font_{name.lower()}.h")
        mkfont.main([TTF, str(px), out_h, "--name", name, "--bpp", "2"])
    finally:
        mkfont.charset = orig_charset
    return out_h

def load_adv_map(hdr_path):
    txt = open(hdr_path, "r", encoding="utf-8").read()
    m = re.search(r"_glyph\[\d+\]\s*=\s*\{(.*?)\};", txt, re.S)
    rows = re.findall(r"\{\s*\d+,\s*(\d+),", m.group(1))
    return [int(x) for x in rows]

def measure_px(text, char_set, advs):
    cps = sorted({0x20} | {ord(c) for c in char_set if ord(c) >= 0x20})
    cp_to_gid = {cp: i + 1 for i, cp in enumerate(cps)}
    total_16 = sum(advs[cp_to_gid[ord(c)]] for c in text)
    return (total_16 + 15) // 16

h_pt = build_minimal_font(18, "PT18", chars_desc)
adv_pt = load_adv_map(h_pt)
adv_eq = adv_pt
adv_desc = adv_pt
chars_eq = chars_desc

# 2. Validate EVERY single title & equation pixel width first!
raw_strings = [] # list of UTF-8 strings to deduplicate & BPE-compress
str_id_map = {}

def reg_str(s):
    if s not in str_id_map:
        str_id_map[s] = len(raw_strings)
        raw_strings.append(s)
    return str_id_map[s]

f_tmp, t_tmp, b_tmp = [], [], []
max_eq_px = 0

for bt, bs, bc, bi, topics in DATA:
    assert measure_px(bt, chars_desc, adv_desc) <= 135, f"Branch title too wide: {bt}"
    assert measure_px(bs, chars_desc, adv_desc) <= 140, f"Branch sub too wide: {bs}"
    t_start = len(t_tmp)
    for tn, flist in topics:
        tpx = measure_px(tn, chars_desc, adv_desc)
        assert tpx <= 176, f"Topic too wide ({tpx}px): {tn}"
        f_start = len(f_tmp)
        for fn, fe, fd in flist:
            fn_px = measure_px(fn, chars_desc, adv_desc)
            assert fn_px <= 228, f"Formula title too wide ({fn_px}px): {fn}"
            eq_px20 = measure_px(fe, chars_eq, adv_eq)
            eq_px16 = measure_px(fe, chars_desc, adv_desc)
            use_small = 0 if eq_px20 <= 224 else 1
            used_px = eq_px16 if use_small else eq_px20
            if used_px > max_eq_px: max_eq_px = used_px
            assert used_px <= 228, f"Equation too wide ({used_px}px): {fe}"
            assert len(fd.encode("utf-8")) < 220, f"Summary too long: {fd}"
            f_tmp.append((reg_str(fn), reg_str(fe), reg_str(fd), use_small))
        t_tmp.append((reg_str(tn), f_start, len(flist)))
    b_tmp.append((reg_str(bt), reg_str(bs), bc, bi, t_start, len(topics)))

# 3. Recursive BPE across ALL strings (titles + equations + summaries)!
from collections import Counter
blobs = [bytearray(s.encode("utf-8")) for s in raw_strings]
used_bytes = {b for bl in blobs for b in bl} | {0}
free_bytes = sorted(set(range(1, 256)) - used_bytes)

bpe_l = [0] * 256
bpe_r = [0] * 256

for tok in free_bytes:
    counts = Counter()
    for bl in blobs:
        for i in range(len(bl) - 1):
            counts[(bl[i], bl[i + 1])] += 1
    if not counts:
        break
    (a, b), best = counts.most_common(1)[0]
    if best < 3:
        break
    bpe_l[tok] = a
    bpe_r[tok] = b
    for idx, bl in enumerate(blobs):
        nb = bytearray()
        i = 0
        while i < len(bl):
            if i + 1 < len(bl) and bl[i] == a and bl[i + 1] == b:
                nb.append(tok)
                i += 2
            else:
                nb.append(bl[i])
                i += 1
        blobs[idx] = nb

# Verify lossless round-trip decompression on ALL strings!
def bpe_decode(comp_bytes):
    out = bytearray()
    stack = list(reversed(comp_bytes))
    while stack:
        c = stack.pop()
        if bpe_l[c] == 0:
            out.append(c)
        else:
            stack.append(bpe_r[c])
            stack.append(bpe_l[c])
    return out.decode("utf-8")

pool = bytearray()
id_to_off = []
for orig_s, comp_bl in zip(raw_strings, blobs):
    assert bpe_decode(comp_bl) == orig_s, f"BPE roundtrip failed for: {orig_s}"
    id_to_off.append(len(pool))
    pool.extend(comp_bl + b"\x00")

assert len(pool) < 65535

def c_byte_array(cname, data):
    lines = [f"static const u8 {cname}[{len(data)}] __attribute__((aligned(4))) = {{"]
    for i in range(0, len(data), 16):
        lines.append("    " + ", ".join(f"0x{b:02x}" for b in data[i:i+16]) + ",")
    lines.append("};")
    return "\n".join(lines)

out_h = os.path.join(ROOT, "fisica_book_data.h")
with open(out_h, "w", encoding="ascii") as f:
    f.write("/* Auto-generated by gen_formulas.py - BPE compressed UTF-8 math + summaries */\n")
    f.write("#ifndef FISICA_BOOK_DATA_H\n#define FISICA_BOOK_DATA_H\n\n")
    f.write(f"#define N_BRANCHES {len(b_tmp)}\n")
    f.write(f"#define N_TOPICS   {len(t_tmp)}\n")
    f.write(f"#define N_FORMULAS {len(f_tmp)}\n\n")

    f.write(c_byte_array("BPE_L", bpe_l) + "\n\n")
    f.write(c_byte_array("BPE_R", bpe_r) + "\n\n")
    f.write(c_byte_array("BPE_POOL", pool) + "\n\n")

    f.write("typedef struct { u16 name_off, eq_off, desc_off; u8 small_eq, pad; } FormulaRec;\n")
    f.write("typedef struct { u16 name_off, f_start; u8 f_count, pad; } TopicRec;\n")
    f.write("typedef struct { u16 title_off, sub_off; u16 color; u8 t_start, t_count; } BranchRec;\n\n")

    f.write(f"static const FormulaRec FORMULAS[{len(f_tmp)}] = {{\n")
    for ni, ei, di, sm in f_tmp:
        f.write(f"    {{ {id_to_off[ni]}u, {id_to_off[ei]}u, {id_to_off[di]}u, {sm}u, 0 }},\n")
    f.write("};\n\n")

    f.write(f"static const TopicRec TOPICS[{len(t_tmp)}] = {{\n")
    for ni, fs, fc in t_tmp:
        f.write(f"    {{ {id_to_off[ni]}u, {fs}u, {fc}u, 0 }},\n")
    f.write("};\n\n")

    f.write(f"static const BranchRec BRANCHES[{len(b_tmp)}] = {{\n")
    for bti, bsi, bc, bi, ts, tc in b_tmp:
        f.write(f"    {{ {id_to_off[bti]}u, {id_to_off[bsi]}u, {bc}, {ts}u, {tc}u }},\n")
    f.write("};\n\n#endif\n")

print(f"SUCCESS! {len(f_tmp)} formulas + summaries! max_eq_px={max_eq_px}px (<=228px)")
print(f"Unified BPE_POOL={len(pool)} bytes (+512B BPE table)!")
