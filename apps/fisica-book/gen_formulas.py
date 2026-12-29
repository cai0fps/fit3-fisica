import os

ROOT = r"C:\Users\caiok\.gemini\antigravity\scratch\fit3-fisica-book"

# Structure: (branch_title, branch_sub, color_macro, icon_sym, [ (topic_name, [ (formula_name, equation), ... ]), ... ])
DATA = [
    ("Fisica 1", "Mecanica", "C_F1", "ICO_F1", [
        ("Cinematica", [
            ("Veloc. Media",     "vm = dS / dt"),
            ("Aceler. Media",    "am = dv / dt"),
            ("Funcao Hor. MRU",  "S = S0 + v * t"),
            ("Veloc. no MRUV",   "v = v0 + a * t"),
            ("Posicao MRUV",     "dS = v0*t + at^2/2"),
            ("Eq. Torricelli",   "v^2 = v0^2 + 2a*dS"),
            ("Queda Livre",      "h = g * t^2 / 2"),
            ("Alcance Obliquo",  "A = v0^2*sin2a / g"),
            ("Altura Maxima",    "H = v0y^2 / (2*g)"),
        ]),
        ("Mov. Circular", [
            ("Periodo e Freq.",  "T = 1 / f"),
            ("Veloc. Angular",   "w = 2 * pi * f"),
            ("Vel. Linear-Ang",  "v = w * R"),
            ("Acel. Centripeta", "acp = v^2 / R"),
            ("Acel. Cp Angular", "acp = w^2 * R"),
            ("Forca Centripeta", "Fcp = m * v^2 / R"),
        ]),
        ("Dinamica", [
            ("2a Lei de Newton", "Fr = m * a"),
            ("Forca Peso",       "P = m * g"),
            ("Forca de Atrito",  "Fat = u * N"),
            ("Lei de Hooke",     "Fel = k * x"),
            ("Plano Inclin. Px", "Px = P * sin(a)"),
            ("Plano Inclin. Py", "Py = P * cos(a)"),
        ]),
        ("Trab. & Energ", [
            ("Trabalho Forca",   "W = F*d * cos(a)"),
            ("Trab. do Peso",    "Wp = m * g * h"),
            ("Potencia Media",   "Pot = W / dt"),
            ("Pot. Instantanea", "Pot = F * v"),
            ("Energia Cinetica", "Ec = m * v^2 / 2"),
            ("Teor. En. Cinet.", "W_res = dEc"),
            ("En. Pot. Gravit.", "Epg = m * g * h"),
            ("En. Pot. Elast.",  "Epe = k * x^2 / 2"),
            ("Rendimento",       "n = P_util / P_tot"),
        ]),
        ("Impulso & Mom", [
            ("Quant. Movimento", "Q = m * v"),
            ("Impulso",          "I = F * dt"),
            ("Teor. do Impulso", "I = Qf - Qi"),
            ("Conservacao Q",    "Q_antes = Q_depois"),
            ("Coef. Restituic.", "e = v_af / v_ap"),
            ("Centro de Massa",  "Xcm = Sum(mx) / M"),
        ]),
        ("Gravit. & Est", [
            ("Torque / Momento", "M = F * d * sin(a)"),
            ("Equil. Estatico",  "Sum F=0 e Sum M=0"),
            ("Gravit. Univers.", "F = G*M*m / r^2"),
            ("Campo Gravitac.",  "g = G * M / r^2"),
            ("Veloc. Orbital",   "vo = sqrt(G*M / r)"),
            ("Veloc. de Escape", "ve = sqrt(2GM / R)"),
            ("2a Lei Kepler",    "dA / dt = const."),
            ("3a Lei Kepler",    "T^2 / r^3 = const."),
            ("En. Pot. Gravit.", "Ep = -G*M*m / r"),
        ]),
    ]),

    ("Fisica 2", "Termo/Ondas", "C_F2", "ICO_F2", [
        ("Hidrostatica", [
            ("Densidade",        "d = m / V"),
            ("Pressao",          "p = F / A"),
            ("Lei de Stevin",    "dp = d * g * h"),
            ("Pressao Total",    "p = p0 + d * g * h"),
            ("Princ. de Pascal", "F1/A1 = F2/A2"),
            ("Empuxo Arquimed.", "E = d_liq*V_sub*g"),
        ]),
        ("Hidrodinamica", [
            ("Vazao Volumet.",   "Z = V / dt = A * v"),
            ("Eq. Continuidade", "A1 * v1 = A2 * v2"),
            ("Eq. de Bernoulli", "p + dgh + dv^2/2"),
        ]),
        ("Termo & Dilat", [
            ("Celsius-Fahrenh.", "C/5 = (F - 32)/9"),
            ("Celsius-Kelvin",   "T(K) = T(C) + 273"),
            ("Variacao Kelvin",  "dT(K) = dT(C)"),
            ("Dilat. Linear",    "dL = L0 * a * dT"),
            ("Dilat. Superfic.", "dA = A0 * b * dT"),
            ("Dilat. Volumetr.", "dV = V0 * y * dT"),
            ("Relacao Coefic.",  "a/1 = b/2 = y/3"),
            ("Dilat. Liquidos",  "dV_r = dV_ap + dV_f"),
            ("Comprim. Final",   "L = L0*(1 + a*dT)"),
        ]),
        ("Calor & Gases", [
            ("Calor Sensivel",   "Q = m * c * dT"),
            ("Capac. Termica",   "C = Q / dT = m * c"),
            ("Calor Latente",    "Q = m * L"),
            ("Trocas de Calor",  "Sum(Q_trocado) = 0"),
            ("Fluxo de Calor",   "Phi = k*A*dT / e"),
            ("Lei Geral Gases",  "p1*V1/T1 = p2*V2/T2"),
            ("Eq. Clapeyron",    "p * V = n * R * T"),
            ("En. Interna Gas",  "U = (3/2)*n*R*T"),
            ("Vel. Quadratica",  "v_rms = sqrt(3RT/M)"),
        ]),
        ("Termodinamica", [
            ("Trab. Isobarico",  "W = p * dV"),
            ("1a Lei da Termo",  "dU = Q - W"),
            ("Transf. Isoterm.", "dU = 0  =>  Q = W"),
            ("Transf. Adiabat.", "Q = 0  => dU = -W"),
            ("Balanco Maquina",  "Qq = W + Qf"),
            ("Rend. Maq. Term.", "n = W / Qq = 1-Qf/Qq"),
            ("Ciclo de Carnot",  "n_max = 1 - Tf/Tq"),
            ("Refrigerador COP", "e = Qf / W"),
            ("Var. Entropia",    "dS = Q / T"),
        ]),
        ("MHS & Ondas", [
            ("Posicao no MHS",   "x = A*cos(w*t + f0)"),
            ("Veloc. Max. MHS",  "v_max = w * A"),
            ("Acel. Max. MHS",   "a_max = w^2 * A"),
            ("Periodo Mola",     "T = 2pi*sqrt(m/k)"),
            ("Periodo Pendulo",  "T = 2pi*sqrt(L/g)"),
            ("Eq. Fund. Onda",   "v = lam * f"),
            ("Vel. Corda Taylor","v = sqrt(F / u)"),
            ("Nivel Sonoro dB",  "B = 10*log(I / I0)"),
            ("Efeito Doppler",   "f'=f*(v+-vo)/(v-+vf)"),
        ]),
    ]),

    ("Fisica 3", "Eletromag.", "C_F3", "ICO_F3", [
        ("Eletrostatica", [
            ("Carga Eletrica",   "Q = n * e"),
            ("Lei de Coulomb",   "F = k*q1*q2 / d^2"),
            ("Campo Eletrico",   "E = F / q"),
            ("Campo Puntiforme", "E = k * Q / d^2"),
            ("En. Pot. Eletr.",  "Epe = k*Q*q / d"),
            ("Potencial Eletr.", "V = k * Q / d"),
        ]),
        ("Trab. & Campo", [
            ("Trabalho Eletr.",  "W_ab = q*(Va - Vb)"),
            ("Campo Uniforme",   "E * d = U"),
            ("Forca no C.E.U.",  "F = q * E"),
        ]),
        ("Circuitos/Ohm", [
            ("Corrente Eletr.",  "i = dQ / dt"),
            ("1a Lei de Ohm",    "U = R * i"),
            ("2a Lei de Ohm",    "R = ro * L / A"),
            ("Potencia Eletr.",  "P = U * i = R*i^2"),
            ("Potencia c/ U,R",  "P = U^2 / R"),
            ("Energia Consum.",  "E = P * dt"),
            ("Gerador Eletrico", "U = E - r * i"),
            ("Receptor Eletr.",  "U = E' + r' * i"),
            ("Lei de Pouillet",  "i = Sum(E)/Sum(R)"),
        ]),
        ("Res. & Capac.", [
            ("Resist. em Serie", "Req = R1 + R2 + ..."),
            ("2 Res. Paralelo",  "Req = R1*R2/(R1+R2)"),
            ("Capacitancia",     "C = Q / U"),
            ("Cap. Placas Par.", "C = e0 * A / d"),
            ("Energia Capacit.", "E = C * U^2 / 2"),
            ("Cap. em Paralelo", "Ceq = C1 + C2"),
            ("Cap. em Serie",    "1/Ceq = 1/C1 + 1/C2"),
            ("Const. Tempo RC",  "tau = R * C"),
            ("Leis Kirchhoff",   "Sum i=0 e Sum U=0"),
        ]),
        ("Magnetismo", [
            ("Forca Mag. Carga", "Fm = q*v*B*sin(a)"),
            ("Raio no Campo B",  "R = m*v / (q * B)"),
            ("Periodo Ciclotr.", "T = 2*pi*m / (q*B)"),
            ("Forca Mag. Fio",   "Fm = B*i*L*sin(a)"),
            ("Campo Fio Reto",   "B = u0*i / (2*pi*r)"),
            ("Campo na Espira",  "B = u0 * i / (2*R)"),
            ("Campo Solenoide",  "B = u0 * N * i / L"),
            ("Forca 2 Fios Par", "F/L = u0*i1*i2/2pid"),
            ("Lei de Ampere",    "Circ(B*dl) = u0*i"),
        ]),
        ("Inducao & CA", [
            ("Fluxo Magnetico",  "Fi = B*A * cos(a)"),
            ("Lei de Faraday",   "fem = -N * dFi/dt"),
            ("Fem Barra Movel",  "fem = B * L * v"),
            ("Auto-Inducao",     "fem = -L * di / dt"),
            ("En. no Indutor",   "E = L * i^2 / 2"),
            ("Transformador",    "U1 / U2 = N1 / N2"),
            ("Valor Eficaz RMS", "U_rms = U_max/sqrt2"),
            ("Reatancia Capac.", "Xc = 1 / (2*pi*f*C)"),
            ("Reatancia Indut.", "XL = 2 * pi * f * L"),
        ]),
    ]),

    ("Fisica 4", "Optica / EM", "C_F4", "ICO_F4", [
        ("Espelhos", [
            ("Foco do Espelho",  "f = R / 2"),
            ("Eq. de Gauss",     "1/f = 1/p + 1/p'"),
            ("Aumento Linear",   "A = i/o = -p' / p"),
            ("Aumento com Foco", "A = f / (f - p)"),
            ("2 Esp. Planos",    "N = (360 / a) - 1"),
            ("Desloc. Imagem",   "d_im = 2 * d_esp"),
        ]),
        ("Refracao", [
            ("Indice Refracao",  "n = c / v"),
            ("Lei de Snell",     "n1*sin(i)=n2*sin(r)"),
            ("Angulo Limite",    "sin(L) = n_me/n_ma"),
            ("Dioptro Plano",    "p' / p = n_ob/n_me"),
            ("Desvio no Prisma", "d = i1 + i2 - A"),
            ("Ang. Prisma",      "A = r1 + r2"),
        ]),
        ("Lentes", [
            ("Vergencia (di)",   "V = 1 / f"),
            ("Eq. Fabricantes",  "V=(n-1)*(1/R1+1/R2)"),
            ("Lentes Justapost", "Veq = V1 + V2"),
            ("Aumento da Lupa",  "G = 1 + 0.25 / f"),
            ("Microscopio Comp", "A = A_obj * A_oc"),
            ("Luneta Astronom.", "G = f_obj / f_oc"),
        ]),
        ("Optica Fisica", [
            ("Interf. de Young", "dy = lam * D / d"),
            ("Max. Interferen.", "d * sin(a) = m*lam"),
            ("Min. Interferen.", "d*sin(a)=(m+0.5)lam"),
            ("Min. Difracao",    "a * sin(a) = m*lam"),
            ("Lei de Malus",     "I = I0 * cos^2(a)"),
            ("Ang. de Brewster", "tan(th_B) = n2 / n1"),
        ]),
        ("Ondas EM", [
            ("Vel. Luz Vacuo",   "c = 1 / sqrt(u0*e0)"),
            ("Relacao E e B",    "E = c * B"),
            ("Pressao Radiacao", "Pr = I / c"),
            ("Dens. En. Eletr.", "uE = e0 * E^2 / 2"),
            ("Dens. En. Magn.",  "uB = B^2 / (2*u0)"),
            ("Intensid. Onda",   "I = E_m*B_m/(2*u0)"),
        ]),
    ]),

    ("Moderna", "Relat/Quant", "C_FM", "ICO_FM", [
        ("Relatividade", [
            ("Fator Lorentz y",  "y = 1/sqrt(1-v2/c2)"),
            ("Dilatacao Tempo",  "dt = y * dt0"),
            ("Contrac. Espaco",  "L = L0 / y"),
            ("Adicao Velocid.",  "u=(v+u')/(1+vu'/c2)"),
            ("Momento Relativ.", "p = y * m * v"),
            ("Energia Repouso",  "E0 = m * c^2"),
            ("Energia Total",    "E = y * m * c^2"),
            ("En. Cinet. Rel.",  "Ec = (y - 1)*m*c^2"),
            ("Relacao E - p",    "E^2 = (pc)^2 + E0^2"),
        ]),
        ("Fotons & Luz", [
            ("Energia do Foton", "E = h * f = h*c/lam"),
            ("Foton em eV/nm",   "E(eV) = 1240/lam_nm"),
            ("Momento do Foton", "p = h / lam = E / c"),
            ("Ef. Fotoeletrico", "Ec_max = h*f - W"),
            ("Funcao Trabalho",  "W = h * f0"),
            ("Potenc. de Corte", "e * V0 = Ec_max"),
        ]),
        ("Quanta & Bohr", [
            ("Onda De Broglie",  "lam = h / (m * v)"),
            ("Incerteza x - p",  "dx * dp >= h/(4*pi)"),
            ("Incerteza E - t",  "dE * dt >= h/(4*pi)"),
            ("Mom. Ang. Bohr",   "L = n * h / (2*pi)"),
            ("Raio de Bohr",     "r_n = n^2 * 0.529 A"),
            ("Niveis Hidrogen.", "E_n = -13.6/n^2 eV"),
            ("Salto Quantico",   "h*f = |E_f - E_i|"),
            ("Eq. de Rydberg",   "1/L = R(1/nf2-1/ni2)"),
            ("Ef. Compton",      "dlam=(h/mc)*(1-cos)"),
        ]),
        ("Radiac. Term.", [
            ("Lei Desloc. Wien", "lam_m * T = 2.9e-3"),
            ("Stefan-Boltzmann", "I = sig * T^4"),
            ("Potencia Irrad.",  "P = e*sig*A * T^4"),
        ]),
        ("Fis. Nuclear", [
            ("Numero de Massa",  "A = Z + N"),
            ("Lei Decaimento",   "N = N0 / 2^(t / T)"),
            ("Meia-Vida T1/2",   "T = ln(2) / lam"),
            ("Atividade Radio.", "A = lam * N"),
            ("Defeito de Massa", "dE = dm * c^2"),
            ("Unid. Massa u",    "1 u = 931.5 MeV/c^2"),
        ]),
    ]),
]

# Validate ASCII and lengths so ZERO strings can wrap or miss glyphs!
all_formulas = []
topics_meta = []   # (topic_name, start_idx, count)
branches_meta = [] # (title, sub, col, ico, topic_start, topic_count)

for b_title, b_sub, b_col, b_ico, topics in DATA:
    assert b_title.isascii() and len(b_title) <= 10, b_title
    assert b_sub.isascii() and len(b_sub) <= 12, b_sub
    t_start = len(topics_meta)
    for t_name, flist in topics:
        assert t_name.isascii() and len(t_name) <= 14, f"Topic too long: {t_name} ({len(t_name)})"
        f_start = len(all_formulas)
        for fname, feq in flist:
            assert fname.isascii() and len(fname) <= 18, f"Formula title too long: {fname} ({len(fname)})"
            assert feq.isascii() and len(feq) <= 20, f"Formula eq too long: {feq} ({len(feq)})"
            all_formulas.append((fname, feq))
        topics_meta.append((t_name, f_start, len(flist)))
    branches_meta.append((b_title, b_sub, b_col, b_ico, t_start, len(topics)))

# Pack strings into ONE flat NUL-separated string table + u16 offsets!
# WHY? Zero pointer relocations for the 360+ strings (keeps .f3x reloc table tiny & fast)!
pool = bytearray()
str_off = {}

def add_str(s):
    if s in str_off:
        return str_off[s]
    off = len(pool)
    pool.extend(s.encode("ascii") + b"\x00")
    str_off[s] = off
    return off

f_entries = []
for fn, fe in all_formulas:
    f_entries.append((add_str(fn), add_str(fe), len(fe)))

t_entries = []
for tn, fs, fc in topics_meta:
    t_entries.append((add_str(tn), fs, fc))

b_entries = []
for bt, bs, bc, bi, ts, tc in branches_meta:
    b_entries.append((add_str(bt), add_str(bs), bc, bi, ts, tc))

out = os.path.join(ROOT, "fisica_book_data.h")
with open(out, "w", encoding="ascii") as f:
    f.write("/* Auto-generated by gen_formulas.py - zero-relocation string pool */\n")
    f.write("#ifndef FISICA_BOOK_DATA_H\n#define FISICA_BOOK_DATA_H\n\n")
    f.write(f"#define N_BRANCHES {len(b_entries)}\n")
    f.write(f"#define N_TOPICS   {len(t_entries)}\n")
    f.write(f"#define N_FORMULAS {len(f_entries)}\n\n")

    f.write(f"static const char STR_POOL[{len(pool)}] __attribute__((aligned(4))) =\n")
    # write pool as hex/escaped bytes
    for i in range(0, len(pool), 24):
        chunk = "".join(f"\\x{b:02x}" for b in pool[i:i+24])
        f.write(f'    "{chunk}"\n')
    f.write(";\n\n")

    f.write("typedef struct { u16 name_off, eq_off; u8 eq_len, pad; } FormulaRec;\n")
    f.write("typedef struct { u16 name_off, f_start; u8 f_count, pad; } TopicRec;\n")
    f.write("typedef struct { u16 title_off, sub_off; u16 color; u8 t_start, t_count; } BranchRec;\n\n")

    f.write(f"static const FormulaRec FORMULAS[{len(f_entries)}] = {{\n")
    for no, eo, el in f_entries:
        f.write(f"    {{ {no}u, {eo}u, {el}u, 0 }},\n")
    f.write("};\n\n")

    f.write(f"static const TopicRec TOPICS[{len(t_entries)}] = {{\n")
    for no, fs, fc in t_entries:
        f.write(f"    {{ {no}u, {fs}u, {fc}u, 0 }},\n")
    f.write("};\n\n")

    f.write(f"static const BranchRec BRANCHES[{len(b_entries)}] = {{\n")
    for bt, bs, bc, bi, ts, tc in b_entries:
        f.write(f"    {{ {bt}u, {bs}u, {bc}, {ts}u, {tc}u }},\n")
    f.write("};\n\n")
    f.write("#endif\n")

print(f"Generated {len(b_entries)} branches, {len(t_entries)} topics, {len(f_entries)} formulas! Pool={len(pool)} bytes -> {out}")
