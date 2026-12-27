# Simpleton

Simpleton è un simulatore didattico di una macchina a memoria, scritto in C.
Accetta programmi macchina `.mspl` da eseguire e sorgenti `.spl` da tradurre
nel formato macchina. La versione descritta in questa guida è quella avviata
da `src/main.c`; `legacy/v1.0/` contiene una versione precedente e separata.

## Compilazione

È necessario GCC e GNU Make. Dalla cartella principale del progetto:

```sh
make
```

In alternativa, compilare tutti i sorgenti:

```sh
gcc -std=c11 -Wall -Wextra -Iinclude src/*.c -lm -o simpleton
```

Su Windows con MinGW:

```powershell
gcc -std=c11 -Wall -Wextra -Iinclude src/*.c -lm -o simpleton.exe
```

Il programma richiede argomenti da riga di comando, quindi `make run` senza
argomenti mostra l'uso corretto ma non avvia un programma.

## Avvio e modalità CLI

La sintassi è:

```text
simpleton <programma.mspl>
simpleton <programma.spl>
simpleton <programma.spl> <percorso_output_senza_estensione> [-e]
```

I percorsi possono essere relativi o assoluti. Se contengono spazi, racchiuderli
tra virgolette secondo la sintassi della shell in uso.

| Comando | Comportamento |
| --- | --- |
| `./simpleton examples/test.mspl` | Carica ed esegue direttamente il programma macchina. |
| `./simpleton examples/test.spl` | Traduce il sorgente in `examples/test.mspl`. |
| `./simpleton examples/test.spl build/somma` | Traduce in `build/somma.mspl` senza eseguirlo. |
| `./simpleton examples/test.spl build/somma -e` | Traduce in `build/somma.mspl` e lo esegue subito. |

### Terzo argomento: percorso di output

Quando `checkParameter` restituisce `3` (`argc == 3` in C), il comando contiene
il nome dell'eseguibile e due argomenti: il sorgente e il percorso di output.
Quest'ultimo è `argv[2]` (terzo elemento della riga di comando, contando
l'eseguibile) ed è il percorso base del file macchina generato. Può comprendere
directory e **non deve avere un'estensione finale**: Simpleton aggiunge sempre
`.mspl`.

Per esempio:

```sh
./simpleton examples/test.spl build/prova
```

genera `build/prova.mspl`. La directory indicata deve già esistere ed essere
scrivibile. Non aggiungere `.mspl` al percorso base, perché il programma
aggiunge comunque l'estensione (ad esempio `prova.mspl` diventerebbe
`prova.mspl.mspl`). Se non si specifica un percorso di output, il nome del
file `.mspl` predefinito deriva dal sorgente: `cartella/nome.spl` diventa
`cartella/nome.mspl`.

L'opzione `-e` è ammessa solo dopo il percorso di output e avvia il file appena
tradotto. I nomi delle estensioni devono essere in minuscolo: `.spl` e `.mspl`.

## Flusso di traduzione

Un file `.spl` contiene un'istruzione per riga. Il traduttore riconosce i nomi
di istruzione elencati più avanti; sono sensibili a maiuscole e minuscole.
L'operando, quando presente, è un indirizzo di memoria **decimale**. Se viene
omesso, il traduttore usa `000`, utile per istruzioni come `NEWLINE`, `HALT`
e operazioni in virgola fissa che non usano un indirizzo.

Le righe vuote e quelle che iniziano esattamente con `//` vengono ignorate.
Non sono supportati commenti in coda a un'istruzione. `END` è un alias di
`HALT`.

Esempio di sorgente:

```text
WRITE 30
WRITE 31
LOAD 30
ADD 31
STORE 32
PRINT 32
END
```

Il traduttore converte ogni nome in un opcode e ogni indirizzo decimale nel
corrispondente campo esadecimale. Il file macchina risultante ha una parola di
cinque cifre esadecimali per riga: due cifre per l'opcode e tre per l'operando.
L'indirizzo `30`, per esempio, viene scritto come `01E`.

Il sorgente d'esempio `examples/test.spl` legge due interi dalle celle 30 e 31,
li somma e stampa il risultato. Per tradurlo ed eseguirlo:

```sh
./simpleton examples/test.spl build/somma -e
```

## Formato dei file macchina `.mspl`

Ogni riga di codice contiene cinque caratteri esadecimali:

```text
OOAAA
││└─── indirizzo/operando: tre cifre esadecimali
└┴──── opcode: due cifre esadecimali
```

Per esempio, `0A01E` significa `WRITE 30`: `0A` è l'opcode esadecimale che
corrisponde al valore decimale 10, e `01E` è l'indirizzo decimale 30. Gli
indirizzi validi per la memoria da 1000 celle sono da 0 a 999, cioè da `000`
a `3E7` in esadecimale.

Il loader ignora righe vuote e righe che iniziano con `//`. Per leggere una
parola, converte i primi due caratteri da esadecimale a decimale e fa lo stesso
con i tre caratteri successivi; poi combina i valori come
`opcode * 1000 + operando`. Il simulatore inizia a eseguire dalla cella 0.
Il formato è pensato per file generati dal traduttore: righe malformate,
indirizzi non validi e programmi più lunghi della memoria non sono validati
completamente.

## Istruzioni

La colonna “Opcode nel file macchina” mostra le due cifre esadecimali da
usare nel file `.mspl`. Nel sorgente `.spl` si scrive invece il nome testuale
e, se richiesto, l'indirizzo decimale.

| Istruzione | Opcode decimale | Opcode nel file macchina | Effetto |
| --- | ---: | --- | --- |
| `WRITE` | 10 | `0A` | Legge un intero e lo salva nella cella indicata. |
| `PRINT` | 11 | `0B` | Stampa l'intero contenuto nella cella indicata. |
| `NEWLINE` | 12 | `0C` | Stampa una nuova riga. |
| `LOAD` | 20 | `14` | Copia una cella nell'accumulatore. |
| `STORE` | 21 | `15` | Copia l'accumulatore in una cella. |
| `LOAD_EAX` | 22 | `16` | Copia una cella nel registro `EAX`. |
| `STORE_EAX` | 23 | `17` | Copia `EAX` in una cella. |
| `ADD` | 30 | `1E` | Somma all'accumulatore il valore della cella indicata. |
| `SUBTRACT` | 31 | `1F` | Sottrae dall'accumulatore il valore della cella indicata. |
| `DIVIDE` | 32 | `20` | Divide l'accumulatore per il valore della cella indicata. |
| `MULTIPLY` | 33 | `21` | Moltiplica l'accumulatore per il valore della cella indicata. |
| `MOD` | 34 | `22` | Calcola il resto della divisione per il valore della cella indicata. |
| `POW` | 35 | `23` | Eleva l'accumulatore alla potenza contenuta nella cella indicata. |
| `BRANCH` | 40 | `28` | Salta all'indirizzo indicato. |
| `BRANCHNEG` | 41 | `29` | Salta se l'accumulatore è negativo. |
| `BRANCHZERO` | 42 | `2A` | Salta se l'accumulatore è zero. |
| `HALT` (`END`) | 43 | `2B` | Termina l'esecuzione e mostra il dump finale. |
| `WRITE_F` | 50 | `32` | Legge un numero in virgola fissa nella cella indicata. |
| `PRINT_F` | 51 | `33` | Stampa la cella indicata come numero in virgola fissa. |
| `ADD_F` | 52 | `34` | Somma i valori in virgola fissa di accumulatore ed `EAX`. |
| `SUBTRACT_F` | 53 | `35` | Sottrae `EAX` dall'accumulatore in virgola fissa. |
| `DIVIDE_F` | 54 | `36` | Divide l'accumulatore per `EAX` in virgola fissa. |
| `MULTIPLY_F` | 55 | `37` | Moltiplica accumulatore ed `EAX` in virgola fissa. |

`WRITE_F` e `PRINT_F` usano l'indirizzo come cella. Le altre operazioni con
suffisso `_F` lavorano direttamente sui registri e ignorano l'operando; prima
di usarle, caricare i valori nell'accumulatore e in `EAX`, ad esempio con
`LOAD` e `LOAD_EAX`.

### Esempio in virgola fissa

```text
WRITE_F 50
WRITE_F 51
LOAD_EAX 51
LOAD 50
DIVIDE_F
STORE 52
PRINT_F 52
END
```

Legge due numeri in virgola fissa nelle celle 50 e 51, divide il primo per il
secondo e stampa il risultato.

## Memoria e registri

La macchina dispone di 1000 celle, numerate da 0 a 999. Il contatore delle
istruzioni parte da 0; il programma può usare le celle non occupate dal codice
come dati.

| Registro | Funzione |
| --- | --- |
| `accumulator` | Registro principale usato dalle operazioni aritmetiche e da `LOAD`/`STORE`. |
| `EAX` | Registro esteso usato dalle operazioni in virgola fissa. |
| `instructionCounter` | Indice della prossima istruzione da eseguire. |
| `instructionRegister` | Istruzione attualmente in esecuzione. |
| `operationCode` | Opcode estratto dall'istruzione. |
| `operand` | Indirizzo o operando dell'istruzione. |
| `stateFlag` | Stato dell'ultima istruzione. |

Per una parola numerica interna `word`, il simulatore ricava i campi così:

```text
operationCode = word / 1000
operand       = word % 1000
```

Le istruzioni di salto aggiornano il contatore prima del successivo prelievo.
Quando il programma termina oppure si verifica un errore, Simpleton mostra i
registri e tutte le celle di memoria.

## Rappresentazione numerica e stati

Gli interi sono conservati come `int`. Il controllo delle operazioni intere
segnala overflow o underflow quando il risultato è minore di `-99.999.999` o
maggiore di `99.999.999`.

I numeri in virgola fissa hanno tre cifre decimali e sono codificati
internamente come:

```text
segno * 10.000.000 + parte_intera * 1.000 + parte_frazionaria
```

Per esempio, `12.345` è codificato come `12345` e `-12.345` come `10012345`.
`WRITE_F` accetta valori da `-9999.999` a `9999.999`.

| Stato | Valore | Significato |
| --- | ---: | --- |
| `OVERF` | -1 | Overflow o underflow numerico. |
| `ERROR` | 0 | Errore di esecuzione, per esempio opcode non valido o divisione per zero. |
| `WRITEY` | 1 | Stato iniziale dell'istruzione. |
| `COMPLETE` | 2 | Istruzione completata. |

Una divisione o un modulo per zero e un esponente negativo in `POW` fermano
l'esecuzione con errore. Un overflow interrompe il ciclo e produce il dump
dello stato.

## Organizzazione del progetto

```text
Simpleton/
├── Makefile
├── README.md
├── CHANGELOG.md
├── include/
│   ├── opcode.h
│   ├── sml.h
│   ├── translater.h
│   └── utils.h
├── src/
│   ├── main.c
│   ├── sml.c
│   ├── translater.c
│   └── utils.c
├── examples/
│   ├── max.spl
│   ├── max.mspl
│   ├── media.spl
│   ├── media.mspl
│   ├── test.spl
│   └── test.mspl
└── legacy/
    └── v1.0/
```

- `src/main.c`: argomenti CLI, traduzione, caricamento ed esecuzione.
- `src/translater.c`: conversione delle istruzioni testuali `.spl` in parole
  macchina `.mspl`.
- `src/sml.c`: implementazione delle istruzioni, gestione dello stato e dump.
- `src/utils.c`: conversioni numeriche e validazione degli argomenti.
- `include/opcode.h`: nomi e codici delle istruzioni disponibili.
- `examples/`: programmi di esempio in formato sorgente e macchina.
- `legacy/v1.0/`: implementazione precedente, non usata dalla build corrente.

## Limiti attuali

- Il traduttore richiede i nomi delle istruzioni esattamente come nella tabella
  e indirizzi decimali; non supporta etichette né commenti a fine riga.
- Il controllo degli argomenti degli opcode e dei limiti degli indirizzi non è
  completo: usare indirizzi validi da 0 a 999 e sorgenti ben formati.
- Il loader si aspetta righe macchina con opcode e operando esadecimali nel
  formato descritto; non valida completamente righe malformate.
- I valori negativi non si possono inizializzare direttamente come parole dati
  nel formato `.mspl`; si possono leggere o calcolare durante l'esecuzione.
- Gli output già esistenti con lo stesso percorso vengono sovrascritti durante
  la traduzione.

## Versioni

| Versione | Modifiche |
| --- | --- |
| 3.0.0 | CLI per eseguire programmi `.mspl` e tradurre sorgenti `.spl`. |
| 2.1.0 | Sorgenti divisi in `src/` e `include/`; aggiunto il Makefile. |
| 2.0.0 | Memoria da 1000 celle e supporto per operazioni in virgola fissa. |
| 1.0.0 | Prima versione, conservata in `legacy/v1.0/`. |

La cronologia completa è in [CHANGELOG.md](CHANGELOG.md).
