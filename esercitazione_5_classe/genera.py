
# Griglia che definisce la forma del personaggio.
# Ogni stringa rappresenta una riga della figura.
# '.' = nessun cubo
# '2', '3', '4' = cubo con altezza pari a quel numero di pixel
GRIGLIA = [
    "....222222....",
    ".222244442222.",
    "24442444424442",
    "22444444444422",
    "22222222222222",
    "22222222222222",
    "33333333333333",
    "...22222222...",
    "...22122122...",
    "...22122122...",
    "...22222222...",
    "..3333333333..",
]

# Lunghezza del lato di un pixel.
S = 0.25

# Coordinate degli 8 vertici di un cubo unitario.
# I primi 4 vertici formano la base inferiore (z = 0).
# Gli ultimi 4 vertici formano la base superiore (z = 1).
CUBO_V = [
    (-.5,-.5,0), (.5,-.5,0), (.5,.5,0), (-.5,.5,0),
    (-.5,-.5,1), (.5,-.5,1), (.5,.5,1), (-.5,.5,1)
]

# Definizione delle 6 facce del cubo.
# Ogni faccia contiene:
# - gli indici dei 4 vertici che la compongono;
# - la normale (nx, ny, nz), già definita.
CUBO_F = [
    ([4,5,6,7], (0,0,1)),    # Faccia superiore (+Z)
    ([3,2,1,0], (0,0,-1)),   # Faccia inferiore (-Z)
    ([1,2,6,5], (1,0,0)),    # Faccia laterale (+X)
    ([0,4,7,3], (-1,0,0)),   # Faccia laterale (-X)
    ([0,1,5,4], (0,-1,0)),   # Faccia laterale (-Y)
    ([3,7,6,2], (0,1,0))     # Faccia laterale (+Y)
]

# Liste che conterranno tutti i vertici e tutte le facce
# di tutti i cubi della figura.
vertici, facce = [], []

# Numero di righe (h) e colonne (w) della griglia.
h, w = len(GRIGLIA), len(GRIGLIA[0])

# Scorre tutte le righe della griglia.
# 'riga' è l'indice della riga e 'testo' è la stringa.
for riga, testo in enumerate(GRIGLIA):

    # Scorre tutti i caratteri della riga.
    # 'col' è l'indice della colonna e 'c' è il carattere.
    for col, c in enumerate(testo):

        # Se il carattere non è una cifra, è un punto:
        # non bisogna creare nessun cubo in questa posizione.
        if not c.isdigit():
            continue

        # Converte il carattere in numero.
        # Esempio: il carattere '3' diventa il numero 3.
        d = int(c)

        # Calcola la posizione orizzontale del cubo.
        # La griglia viene centrata rispetto all'asse X.
        cx = (col - w / 2 + 0.5) * S

        # Calcola la posizione verticale del cubo.
        # Le righe iniziali della griglia si trovano più in alto.
        cy = (h - riga) * S

        # Indice del primo vertice del nuovo cubo
        # all'interno della lista generale dei vertici.
        base = len(vertici)

        # Crea gli 8 vertici del cubo.
        for (x, y, z) in CUBO_V:

            # Scala e sposta ogni vertice:
            # x e y determinano la posizione nella griglia;
            # z determina l'altezza del cubo.
            vertici.append((
                cx + x*S,
                cy + y*S,
                z*d*S
            ))

        # Aggiunge le 6 facce del cubo.
        for idx, n in CUBO_F:

            # Gli indici originali vanno adattati alla posizione
            # dei vertici di questo cubo nella lista generale.
            # La normale n viene copiata senza essere calcolata.
            facce.append((
                [base + i for i in idx],
                n
            ))

# Apre (o crea) poliedro.txt in modalità scrittura.
# Se il file esiste già, il contenuto precedente viene sostituito.
with open("poliedro.txt", "w") as f:

    # Scrive nella prima riga il numero totale di vertici
    # e il numero totale di facce.
    f.write(f"{len(vertici)} {len(facce)}\n\n")

    # Scrive le coordinate x, y, z di tutti i vertici.
    # Ogni coordinata viene scritta con 4 cifre decimali.
    for v in vertici:
        f.write("%.4f %.4f %.4f\n" % v)

    # Lascia una riga vuota tra vertici e facce.
    f.write("\n")

    # Scrive tutte le facce e le relative normali.
    for idx, n in facce:

        # '4' indica che ogni faccia del cubo ha 4 vertici.
        # Seguono gli indici dei vertici e le 3 componenti
        # della normale nx, ny, nz.
        f.write(
            "4 " + " ".join(map(str, idx))
            + "  %.1f %.1f %.1f\n" % n
        )
