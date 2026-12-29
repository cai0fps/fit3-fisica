# -*- coding: utf-8 -*-
import os, sys, shutil
from collections import Counter
from PIL import Image, ImageDraw

sys.path.insert(0, r"C:\Users\caiok\.gemini\antigravity\scratch\fit3-battery-temp\toolkit\src\assets")
import mkfont

ROOT = r"C:\Users\caiok\.gemini\antigravity\scratch\fit3-fisica-dia"
TTF  = r"C:\Users\caiok\.gemini\antigravity\scratch\fit3-fisica-book\Roboto-Medium.ttf"
os.makedirs(ROOT, exist_ok=True)

# Reuse launcher icon & 28x28 branch icons
shutil.copyfile(
    r"C:\Users\caiok\.gemini\antigravity\scratch\fit3-fisica-book\fisica_book_assets.h",
    os.path.join(ROOT, "fisica_dia_assets.h")
)

# 80 Everyday Physics Explanations (5 branches x 16 items each)
DATA = [
    ("Física 1", "Mecânica", "C_F1", [
        ("Cinto de segurança",
         "Na freada brusca, seu corpo tende a continuar em movimento por Inércia. O cinto aplica força para freá-lo junto com o carro.",
         "1ª Lei de Newton · I = F·Δt"),
        ("Como avião voa?",
         "A asa inclinada desvia o ar para baixo (ação/reação) e o ar passa mais rápido em cima, reduzindo a pressão superior (sustentação).",
         "3ª Lei + Bernoulli"),
        ("Satélites não caem?",
         "Eles ESTÃO caindo o tempo todo! Mas vão tão rápido para o lado (~7,7 km/s na ISS) que a Terra se curva na mesma taxa.",
         "Fcp = Fg · v = √(GM/r)"),
        ("Curva na estrada",
         "Para fazer a curva, o atrito dos pneus gera a força centrípeta. Se a pista está molhada ou rápido demais, o carro sai pela tangente.",
         "Fcp = m·v²/R ≤ μ·N"),
        ("Patins no gelo",
         "A lâmina fina concentra o peso numa área mínima, gerando alta pressão e atrito que cria uma película fina de água lubrificante.",
         "p = F / A · Fat = μ·N"),
        ("Alavanca / Pé-de-cabra",
         "Aumentando a distância do ponto de apoio (braço d), você faz menos força para gerar o mesmo torque e erguer objetos pesados.",
         "Torque: M = F · d"),
        ("Airbag salva vidas",
         "A variação do momento (m·v) é a mesma na batida, mas o airbag aumenta o tempo Δt da parada, reduzindo drasticamente a força F.",
         "F = ΔQ / Δt"),
        ("Pneu tem sulcos?",
         "Os canais escoam a água na chuva para manter a borracha em contato direto com o asfalto e evitar aquaplanagem (perda de atrito).",
         "Fat = μ · N"),
        ("Foguete no vácuo",
         "Não precisa de ar para empurrar! Ele ejeta gases quentes para trás com enorme velocidade e, por ação e reação, é empurrado para frente.",
         "3ª Lei · Conserv. de Q"),
        ("Peso no elevador",
         "Quando o elevador acelera subindo, o piso empurra mais forte (você se sente mais pesado). Acelerando descendo, parece mais leve!",
         "N = m·(g ± a)"),
        ("Paraquedas freia?",
         "A grande área do paraquedas aumenta muito o arrasto do ar até empatar com o peso. A aceleração zera e você desce em velocidade constante.",
         "F_arrasto = P (v terminal)"),
        ("Montanha-russa",
         "Sem motor no trajeto: no topo alto há muita energia potencial (mgh), que vira energia cinética (velocidade) nas descidas e loopings.",
         "Em = Ec + Epg = const."),
        ("Por que há marés?",
         "A gravidade da Lua puxa com mais força a água do lado voltado para ela (e menos do lado oposto), criando duas marés altas por dia.",
         "F = G·M·m / r²"),
        ("Pião não cai girando",
         "Girando rápido, o pião tem grande momento angular (L) que resiste a mudanças de direção, mantendo o eixo em pé (efeito giroscópio).",
         "Conserv. Momento Angular"),
        ("Bola com efeito (gol)",
         "A bola girando arrasta ar de um lado e freia do outro, criando diferença de pressão lateral que curva a trajetória (Efeito Magnus).",
         "Efeito Magnus · Bernoulli"),
        ("Queda: pena vs pedra",
         "No ar, a pena cai devagar só por causa do arrasto! No vácuo (como na Lua), ambos caem exatamente juntos com a mesma aceleração g.",
         "h = g·t²/2 (indep. de m)"),
    ]),

    ("Física 2", "Fluidos/Ondas", "C_F2", [
        ("Por que o gelo boia?",
         "Ao congelar, as moléculas de água formam cristais com espaços vazios, ficando menos densas (0,92 g/cm³) que a água líquida (1,0).",
         "Empuxo: E = ρlíq·Vsub·g"),
        ("Navio de aço boia?",
         "Embora o aço seja denso, o casco é oco e cheio de ar: a densidade MÉDIA do navio fica menor que a da água, deslocando muito líquido!",
         "ρ_média < ρ_água · E = P"),
        ("Canudinho puxa suco?",
         "Você não 'puxa' o suco: ao sugar o ar, reduz a pressão dentro do canudo, e a pressão atmosférica lá fora empurra o líquido para cima!",
         "p_atm > p_interna"),
        ("Ouvido entope no avião",
         "Ao subir a serra ou decolar, a pressão externa cai (Stevin). O ar preso atrás do tímpano empurra para fora até você bocejar e igualar.",
         "Lei de Stevin: Δp = ρ·g·h"),
        ("Freio hidráulico",
         "A força do seu pé no pedal cria pressão no óleo; pelo Princípio de Pascal, essa pressão se multiplica nos pistões grandes das rodas.",
         "Pascal: F₁/A₁ = F₂/A₂"),
        ("Mangueira apertada",
         "Apertando a ponta você diminui a área A. Como a vazão de água (A·v) é constante, a velocidade v dispara e o jato vai bem mais longe!",
         "Continuidade: A₁·v₁ = A₂·v₂"),
        ("Como geladeira funciona?",
         "Um gás refrigerante evapora dentro (roubando calor dos alimentos) e o compressor o condensa atrás na grade, jogando calor fora.",
         "2ª Lei Termo · COP = Qf/W"),
        ("Calor vai pro frio?",
         "Pela 2ª Lei da Termodinâmica, a energia se espalha espontaneamente para aumentar a desordem (entropia). O inverso exige trabalho!",
         "2ª Lei · ΔS ≥ 0"),
        ("Panela de pressão",
         "A tampa vedada acumula vapor e sobe a pressão interna. Com mais pressão, a água ferve a ~120 °C em vez de 100 °C, cozinhando rápido.",
         "Maior p => Maior Tebulição"),
        ("Suor esfria o corpo?",
         "Para evaporar na sua pele, a água do suor precisa absorver calor latente do seu próprio corpo, baixando sua temperatura.",
         "Q = m · L (vaporização)"),
        ("Garrafa térmica",
         "Vácuo entre paredes bloqueia condução e convecção; o espelho interno reflete a radiação infravermelha. Mantém quente ou frio!",
         "Condução · Convecção · Rad."),
        ("Brisa na praia",
         "De dia a areia esquenta mais rápido que o mar: o ar quente sobe na areia e o ar fresco do mar sopra para a praia (convecção).",
         "c_areia < c_água · Q = mcΔT"),
        ("Trovão atrasa do raio?",
         "A luz chega quase na hora (300.000 km/s), mas o som viaja a ~343 m/s. A cada 3 segundos de atraso, o raio caiu a ~1 km!",
         "d = 343 · Δt"),
        ("Eco vs Reverberação",
         "O ouvido distingue dois sons se chegarem com ≥ 0,1 s de diferença (~17 m até a parede = Eco). Abaixo disso, eles se misturam (Reverberação).",
         "Eco: Δt ≥ 0,1s (d ≥ 17m)"),
        ("Violão: grave e agudo",
         "Cordas mais grossas (maior μ) ou frouxas vibram mais devagar (grave). Apertar a casa encurta L e aumenta a frequência (som agudo)!",
         "v = √(F/μ) · v = λ·f"),
        ("Sirene muda de som?",
         "Quando a ambulância se aproxima, comprime as ondas sonoras (maior frequência = agudo). Afastando, estica as ondas (grave): Efeito Doppler!",
         "f' = f·(v ± vo)/(v ± vf)"),
    ]),

    ("Física 3", "Eletromag.", "C_F3", [
        ("Choque na maçaneta",
         "Atrito com roupa/carpete acumula elétrons no seu corpo (eletrização). Ao tocar metal aterrado, a carga descarrega de uma vez.",
         "Q = n · e · Atrito"),
        ("Chuveiro elétrico",
         "A corrente passa por uma resistência metálica que esquenta (Efeito Joule). No modo Inverno a resistência é MENOR para dar MAIS potência!",
         "P = U² / R (Efeito Joule)"),
        ("Carregador sem fio",
         "Uma bobina na base cria campo magnético alternado que atravessa a bobina do celular/relógio, induzindo corrente elétrica sem fios.",
         "Lei de Faraday: ε = -ΔΦ/Δt"),
        ("Como micro-ondas aquece?",
         "Ondas de 2,45 GHz fazem moléculas polares de água girarem bilhões de vezes por segundo; o atrito entre elas gera calor.",
         "Ressonância · Ondas EM"),
        ("Para-raios nas pontas",
         "Cargas se concentram em pontas finas (Poder das Pontas), criando campo elétrico intenso que atrai o raio e o guia com segurança ao solo.",
         "E intenso nas pontas"),
        ("Bússola aponta Norte?",
         "O núcleo líquido metálico da Terra gera um campo magnético. O polo Norte da agulha é atraído pelo Sul magnético (perto do Norte geográfico).",
         "Campo Magnético Terrestre"),
        ("Disjuntor desarma?",
         "No curto-circuito a resistência cai quase a zero e a corrente dispara, podendo derreter fios. O disjuntor abre o circuito antes do incêndio.",
         "i = U / R (R => 0 => i máx)"),
        ("Fios são de cobre?",
         "O cobre tem baixíssima resistividade elétrica (só perde para a prata), conduzindo corrente com pouca perda de energia em calor.",
         "R = ρ · L / A"),
        ("Carro protege de raio?",
         "Sim! A lataria metálica age como Gaiola de Faraday: as cargas ficam só na superfície externa e o campo elétrico interno é ZERO.",
         "Gaiola de Faraday (E_in = 0)"),
        ("Motor elétrico gira",
         "Corrente numa bobina dentro de um campo magnético sofre força magnética em sentidos opostos de cada lado, gerando torque contínuo.",
         "Fm = B·i·L·sen(θ)"),
        ("Usina hidrelétrica",
         "A queda d'água gira turbinas acopladas a ímãs/bobinas; a variação do fluxo magnético induz corrente alternada para a cidade.",
         "Faraday: ε = -N·ΔΦ/Δt"),
        ("Transformador de poste",
         "Usa duas bobinas com números diferentes de voltas (N₁ e N₂) para baixar a alta tensão da rede para 127/220 V (só funciona em CA!).",
         "U₁ / U₂ = N₁ / N₂"),
        ("Aurora Boreal",
         "Partículas carregadas do Sol são guiadas pelo campo magnético da Terra até os polos, onde colidem com gases da atmosfera e emitem luz!",
         "Fm = |q|·v·B·sen(θ)"),
        ("Como alto-falante toca?",
         "O sinal de áudio varia a corrente numa bobina perto de um ímã, empurrando e puxando o cone de papel para vibrar o ar e criar som.",
         "Eletroímã · Fm = B·i·L"),
        ("Tomada 110V vs 220V",
         "Para a MESMA potência (P = U·i), em 220 V a corrente i cai pela metade! Isso permite usar fios mais finos e com menos perda por calor.",
         "P = U·i · Perda = R·i²"),
        ("Pássaro no fio não morre",
         "Com as duas patas no mesmo fio, quase não há diferença de potencial (U ≈ 0) entre elas; logo, não passa corrente pelo corpo do pássaro.",
         "i = U / R (U ≈ 0 => i ≈ 0)"),
    ]),

    ("Física 4", "Luz & Cores", "C_F4", [
        ("Por que o céu é azul?",
         "As moléculas do ar espalham muito mais a luz azul (comprimento de onda curto) do que a vermelha (Espalhamento Rayleigh).",
         "Espalhamento ~ 1 / λ⁴"),
        ("Pôr do sol vermelho",
         "No horizonte, a luz atravessa muito mais atmosfera: quase todo o azul já foi espalhado antes, restando o laranja e o vermelho.",
         "λ_vermelho > λ_azul"),
        ("Como nasce arco-íris?",
         "Gotas de chuva refratam a luz solar, refletem internamente e separam cada cor porque cada frequência tem um índice n diferente.",
         "Dispersão + Lei de Snell"),
        ("Miragem no asfalto",
         "O ar bem quente junto ao asfalto tem menor índice de refração. A luz do céu curva para cima, parecendo uma poça d'água no chão.",
         "Refração em camadas de ar"),
        ("Fibra óptica",
         "A luz entra no núcleo de vidro e bate nas paredes acima do ângulo limite, sofrendo Reflexão Total Interna sem escapar por quilômetros.",
         "sen(L) = n_casca / n_núcleo"),
        ("Miopia vs Hipermetr.",
         "Na miopia a imagem forma ANTES da retina (corrige com lente divergente). Na hipermetropia forma DEPOIS (lente convergente).",
         "V = 1/f (dioptrias)"),
        ("Piscina parece rasa?",
         "A luz que sai do fundo dobra ao passar da água para o ar (Snell). Nosso cérebro prolonga o raio em linha reta, vendo o fundo mais alto.",
         "p' / p = nar / nágua"),
        ("Espelho de loja/garagem",
         "Espelhos convexos sempre formam imagens virtuais, direitas e menores — o que amplia muito o campo de visão para segurança.",
         "1/f = 1/p + 1/p' (f < 0)"),
        ("Óculos polarizados",
         "Luz refletida em água/asfalto vibra na horizontal. O filtro polarizador vertical bloqueia esse reflexo e corta o ofuscamento!",
         "Lei de Malus: I = I₀·cos²θ"),
        ("Por que vemos cores?",
         "Uma folha é verde porque absorve as outras cores da luz branca e reflete o verde. Sob luz vermelha pura, a folha verde parece PRETA!",
         "Reflexão seletiva de λ"),
        ("Fogo com lupa no Sol",
         "A lupa é uma lente convergente: raios paralelos do Sol se concentram todos no ponto focal (f), concentrando calor suficiente para acender.",
         "Raios paralelos => Foco f"),
        ("Bolha de sabão colorida",
         "A luz reflete na face externa e interna da película fina; as ondas interferem entre si, reforçando cores diferentes conforme a espessura.",
         "Interferência em película"),
        ("Céu da Lua é preto?",
         "Mesmo de dia! Como a Lua não tem atmosfera para espalhar a luz solar, o céu fica totalmente negro e o Sol brilha intenso.",
         "Sem ar => Sem espalhamento"),
        ("Eclipse Solar e Lunar",
         "Como a luz viaja em linha reta, quando a Lua entra entre o Sol e a Terra projeta sombra (Eclipse Solar); na sombra da Terra é Lunar.",
         "Propagação retilínea da luz"),
        ("Câmera e Olho humano",
         "O cristalino (lente convergente) projeta uma imagem real e INVERTIDA na retina; o cérebro se encarrega de desvirar para você!",
         "1/f = 1/p + 1/p' (p' > 0)"),
        ("Espelho retrovisor",
         "O aviso 'mais perto do que parece' existe porque o espelho convexo reduz o tamanho da imagem, enganando nossa noção de distância.",
         "Espelho convexo: A < 1"),
    ]),

    ("Moderna", "Quântica/Rel.", "C_FM", [
        ("GPS usa Einstein!",
         "Nos satélites GPS o relógio atrasa pela velocidade (Relat. Especial) e adianta pela menor gravidade (Geral). Sem corrigir, erraria ~11 km/dia!",
         "Δt = γ·Δt₀ + Relat. Geral"),
        ("Painel solar",
         "Fótons de luz com energia suficiente (h·f) arrancam elétrons do silício (Efeito Fotoelétrico), gerando corrente elétrica contínua.",
         "Ec = h·f - Φ"),
        ("Cor do LED",
         "Quando elétrons saltam para um nível de energia menor no semicondutor, emitem um fóton cuja cor depende exatamente da diferença ΔE.",
         "h·f = ΔE · E ≈ 1240/λ"),
        ("Raio-X atravessa pele?",
         "Raios-X têm altíssima frequência e energia, passando por tecidos moles; mas os ossos (ricos em cálcio denso) absorvem e fazem sombra.",
         "E = h·f (f muito alta)"),
        ("Laser vs Lâmpada",
         "A lâmpada emite luz caótica em várias cores e direções. O laser usa emissão estimulada: fótons idênticos, mesma cor, fase e direção.",
         "Emissão Estimulada"),
        ("Microscópio eletrôn.",
         "Elétrons acelerados têm comprimento de onda de De Broglie muito menor que a luz visível, permitindo enxergar vírus e átomos!",
         "λ = h / (m·v)"),
        ("Carbono-14 (Fósseis)",
         "Todo ser vivo absorve C-14. Ao morrer, ele decai pela metade a cada 5.730 anos. Medindo quanto sobrou, calcula-se a idade do fóssil!",
         "N = N₀ / 2^(t / T)"),
        ("Energia nuclear",
         "Na fissão (usinas) ou fusão (Sol), uma fração minúscula de massa some e vira energia gigantesca multiplicada por c².",
         "ΔE = Δm · c²"),
        ("Ressonância Magnética",
         "Um superímã alinha o spin dos prótons da água no seu corpo; pulsos de rádio os desviam e o sinal de retorno monta imagens 3D sem radiação!",
         "Spin nuclear + Radiofreq."),
        ("Memória SSD (Túnel)",
         "Elétrons atravessam uma barreira isolante que classicamente seria impossível: é o Efeito Túnel quântico gravando os bits do seu SSD!",
         "Tunelamento Quântico"),
        ("Gato de Schrödinger",
         "Experimento mental para ilustrar a superposição quântica: antes da medição, sistemas microscópicos existem em combinação de estados.",
         "Superposição Quântica"),
        ("PET-Scan (Antimatéria)",
         "Usa pósitrons (anti-elétrons) que aniquilam com elétrons do corpo virando dois fótons gama em direções opostas para mapear tumores.",
         "e⁻ + e⁺ => 2 γ (E = mc²)"),
        ("Como sabemos o Sol?",
         "Cada elemento químico absorve/emite cores exclusivas (níveis de Bohr). Analisando a luz das estrelas, descobrimos do que são feitas!",
         "Espectroscopia · h·f = ΔE"),
        ("Buraco Negro",
         "Região onde a massa é tão compacta que a velocidade de escape supera a velocidade da luz c — nada, nem a luz, consegue sair do horizonte.",
         "ve = √(2GM/R) > c"),
        ("Relógio Atômico",
         "Mede a frequência exata de transição quântica do átomo de Césio-133 (~9,19 bilhões Hz): erra menos de 1 segundo em milhões de anos!",
         "Transição hiperfina Cs-133"),
        ("Trem Maglev",
         "Supercondutores resfriados perdem toda resistência elétrica e expulsam campos magnéticos (Efeito Meissner), fazendo o trem levitar!",
         "R = 0 · Efeito Meissner"),
    ]),
]

# Build minimal PT18 font
UI_FIXED = "Física no Dia1234567890/<>AntPróxVoltar·()?"
chars = set(UI_FIXED)
for bt, bs, _, items in DATA:
    chars.update(bt); chars.update(bs)
    for q, exp, law in items:
        chars.update(q); chars.update(exp); chars.update(law)

cps = sorted({0x20} | {ord(c) for c in chars if ord(c) >= 0x20})
mkfont.POLISH = ""
orig_cs = mkfont.charset
mkfont.charset = lambda extra="", polish=False: cps
try:
    mkfont.main([TTF, "18", os.path.join(ROOT, "font_pt18.h"), "--name", "PT18", "--bpp", "2"])
finally:
    mkfont.charset = orig_cs

# BPE compress all strings
raw_strings, str_map = [], {}
def reg(s):
    if s not in str_map:
        str_map[s] = len(raw_strings)
        raw_strings.append(s)
    return str_map[s]

b_tmp, q_tmp = [], []
for bt, bs, bc, items in DATA:
    q_start = len(q_tmp)
    for q, exp, law in items:
        assert len(exp.encode("utf-8")) < 245, f"Exp too long: {q}"
        q_tmp.append((reg(q), reg(exp), reg(law)))
    b_tmp.append((reg(bt), reg(bs), bc, q_start, len(items)))

blobs = [bytearray(s.encode("utf-8")) for s in raw_strings]
used = {b for bl in blobs for b in bl} | {0}
free_b = sorted(set(range(1, 256)) - used)
bpe_l, bpe_r = [0]*256, [0]*256

for tok in free_b:
    cnt = Counter()
    for bl in blobs:
        for i in range(len(bl) - 1):
            cnt[(bl[i], bl[i+1])] += 1
    if not cnt: break
    (a, b), best = cnt.most_common(1)[0]
    if best < 3: break
    bpe_l[tok] = a; bpe_r[tok] = b
    for idx, bl in enumerate(blobs):
        nb = bytearray(); i = 0
        while i < len(bl):
            if i + 1 < len(bl) and bl[i] == a and bl[i+1] == b:
                nb.append(tok); i += 2
            else:
                nb.append(bl[i]); i += 1
        blobs[idx] = nb

def bpe_dec(comp):
    out = bytearray(); stk = list(reversed(comp))
    while stk:
        c = stk.pop()
        if bpe_l[c] == 0: out.append(c)
        else: stk.append(bpe_r[c]); stk.append(bpe_l[c])
    return out.decode("utf-8")

pool = bytearray(); id_off = []
for orig, comp in zip(raw_strings, blobs):
    assert bpe_dec(comp) == orig
    id_off.append(len(pool))
    pool.extend(comp + b"\x00")

def c_arr(name, data):
    lines = [f"static const u8 {name}[{len(data)}] __attribute__((aligned(4))) = {{"]
    for i in range(0, len(data), 16):
        lines.append("    " + ", ".join(f"0x{b:02x}" for b in data[i:i+16]) + ",")
    lines.append("};")
    return "\n".join(lines)

out_h = os.path.join(ROOT, "fisica_dia_data.h")
with open(out_h, "w", encoding="ascii") as f:
    f.write("/* Auto-generated by gen_dia.py - 80 everyday phenomena */\n#ifndef FISICA_DIA_DATA_H\n#define FISICA_DIA_DATA_H\n\n")
    f.write(f"#define N_BRANCHES {len(b_tmp)}\n#define N_ITEMS {len(q_tmp)}\n\n")
    f.write(c_arr("BPE_L", bpe_l) + "\n\n")
    f.write(c_arr("BPE_R", bpe_r) + "\n\n")
    f.write(c_arr("BPE_POOL", pool) + "\n\n")
    f.write("typedef struct { u16 q_off, exp_off, law_off, pad; } ItemRec;\n")
    f.write("typedef struct { u16 title_off, sub_off, color; u8 start, count; } BranchRec;\n\n")
    f.write(f"static const ItemRec ITEMS[{len(q_tmp)}] = {{\n")
    for qi, ei, li in q_tmp:
        f.write(f"    {{ {id_off[qi]}u, {id_off[ei]}u, {id_off[li]}u, 0 }},\n")
    f.write("};\n\n")
    f.write(f"static const BranchRec BRANCHES[{len(b_tmp)}] = {{\n")
    for bti, bsi, bc, st, ct in b_tmp:
        f.write(f"    {{ {id_off[bti]}u, {id_off[bsi]}u, {bc}, {st}u, {ct}u }},\n")
    f.write("};\n\n#endif\n")

print(f"OK! {len(b_tmp)} branches, {len(q_tmp)} everyday explanations! BPE_POOL={len(pool)} bytes")
