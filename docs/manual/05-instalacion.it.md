---
title: 'Impianto: linee, ingressi e uscite'
orden: '05'
---

# Impianto: linee, ingressi e uscite

Queste schermate definiscono come è composto l'impianto. Normalmente le configura l'installatore una sola volta. Vedi prima [Come funzionano le schermate di impostazione](04-configuracion.md#come-funzionano-le-schermate-di-impostazione).

## Generale

Dati dell'impianto. La schermata è lunga: scorri verso il basso per vedere tutti i campi.

![Impostazioni generali](img/general.png)
<!-- CAPTURA: reemplazar img/general.png por foto real; agregar una segunda captura con la parte de abajo (notas e información) -->

| Campo | Descrizione |
|---|---|
| Nome dell'impianto | Mostrato nella schermata principale quando tutto è normale |
| Manuali di sistema in URL | Indirizzo web dei manuali del sistema |
| Scheda estintori, manichette antincendio ed EFAISA | Indirizzo web della scheda di controllo |
| Posizione dell'apparecchio | Dove è installato il pannello |
| URL cloud | Indirizzo del servizio cloud |
| Filtra linee | Attiva il filtro di rilevazione delle linee |
| Relè di taglio | Abilita il relè di taglio |
| Data e ora | Data e ora attuali della centrale (sola lettura) |
| Tipo di sistema | Numero di linee e ingressi dell'apparecchio (sola lettura) |
| Note | Testo libero per il personale dell'impianto |

In fondo vengono mostrate informazioni tecniche della centrale (memoria e versione).

## Linee di rilevazione

![Linee di rilevazione](img/lineas.png)
<!-- CAPTURA: reemplazar img/lineas.png por foto real -->

| Campo | Descrizione |
|---|---|
| Abilita filtro di rilevazione | Si applica a **tutte** le linee. Un allarme o guasto viene confermato solo se dura 5 secondi. Evita falsi allarmi dovuti a disturbi brevi |
| Abilitata | Se deselezionata, la linea non viene sorvegliata e non compare nella schermata principale |
| Doppio rilevamento | Modalità di rilevazione a doppio sensore |
| Nome della linea | Nome mostrato nelle barre di avviso. Usa nomi chiari: *Magazzino*, *Piano superiore* |
| URL della telecamera | Indirizzo di una telecamera associata alla linea (opzionale) |

## Ingressi

![Ingressi](img/entradas.png)
<!-- CAPTURA: reemplazar img/entradas.png por foto real; mostrar la lista desplegable de tipos abierta -->

| Campo | Descrizione |
|---|---|
| Abilitato | Se deselezionato, l'ingresso viene ignorato |
| Nome dell'ingresso | Nome mostrato nelle barre di avviso |
| Tipo di ingresso | Funzione dell'ingresso: allarme, allarme tecnico, guasto, pulsante di scarica manuale, ecc. |
| Zona | Zona a cui appartiene (in base al tipo) |
| URL della telecamera | Telecamera associata (opzionale) |

## Timer delle uscite

Configura quando e per quanto tempo si attiva ogni relè di uscita.

![Timer delle uscite](img/salidas.png)
<!-- CAPTURA: reemplazar img/salidas.png por foto real -->

| Campo | Descrizione |
|---|---|
| Abilitata | Attiva l'uso dell'uscita |
| Nome dell'uscita | Nome descrittivo (*Sirena*, *Taglio gas*) |
| Ritardo | Tempo di attesa prima di attivare il relè |
| Permanenza | Tempo in cui il relè resta attivo |
| Sequenza abilitata | Attiva un ciclo ripetitivo (acceso / spento) |
| Rit. seq. / Perm. seq. | Tempi di ogni ciclo della sequenza |
| Ripetizioni | Numero di cicli |

Le uscite fisse sono: Relè allarme Rischio 1, 2 e 3, e Relè Furto. Negli apparecchi modulari compaiono anche i relè dei moduli (*M_O1 - Relè 1*, ecc.).

## Zone antintrusione

![Zone antintrusione](img/zonas-robo.png)
<!-- CAPTURA: reemplazar img/zonas-robo.png por foto real -->

| Campo | Descrizione |
|---|---|
| Abilitata | Attiva la zona |
| Nome della zona | Nome mostrato negli eventi |
| Dispositivi per attivare | Quanti dispositivi devono rilevare per far scattare l'allarme (da 0 a 10) |
| URL della telecamera | Telecamera associata (opzionale) |
