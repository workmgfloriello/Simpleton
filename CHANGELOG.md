# Changelog
## 3.0.0
- Introdotta la traduzione dei sorgenti `.spl` con istruzioni mnemoniche in file macchina `.mspl`.
- Aggiornata la CLI: esecuzione diretta dei `.mspl`, traduzione dei `.spl`, scelta di un percorso di output personalizzato e opzione `-e` per tradurre ed eseguire.
- Il percorso di output personalizzato può includere directory e non richiede l'estensione: il programma aggiunge `.mspl`.
- Centralizzata la definizione degli opcode e aggiunti il traduttore e la conversione degli indirizzi nel formato macchina.
- Aggiornati i nomi delle istruzioni di input/output (`WRITE`, `PRINT`, `WRITE_F`, `PRINT_F`) e aggiunto `END` come alias di `HALT`.
- Aggiornati e aggiunti esempi `.spl`/`.mspl`; documentati CLI, linguaggio sorgente, formato macchina, istruzioni e limiti in `README.md`.

## 2.2.0
- Il programma da eseguire va passatto da riga di comando come un normale compilatore.
- Le istruzioni non hanno piu bidogno del "+" d'avanti
## 2.1.0
- Sorgenti divisi in `src/` e `include/`.
- Esempi in `examples/`, vecchia versione in `legacy/v1.0/`.
- Aggiunto Makefile; WRITEME rinominato in `WRITEME.md` e aggiornato.

## 2.0.0
- Stato del progetto al primo commit.
- Memoria da 1000 celle.
- Gestisce trammite funzioni separate i numeri FLOAT.
- Gestisce trammite funzioni separate le STRING.
## 1.0.0
   - Le istruzioni sono in HEX a livello del macchina.
   - Gestisce solamente numeri interi.
   - Memoria da 100 celle.