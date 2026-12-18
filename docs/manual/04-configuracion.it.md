---
title: Impostazioni
orden: '04'
---

# Impostazioni

Dal display si può configurare quasi tutto ciò che si configura dalla pagina web della centrale. Per entrare: pulsante dell'**ingranaggio blu** nella schermata principale e codice di **livello 2**.

![Menu di impostazioni](img/config.png)
<!-- CAPTURA: reemplazar img/config.png por foto real del menú -->

| Pulsante | A cosa serve | Capitolo |
|---|---|---|
| Generale | Nome dell'impianto, posizione, note, opzioni generali | [Generale](05-instalacion.md#generale) |
| Linee di rilev. | Nome, abilitazione e modalità di ogni linea | [Linee](05-instalacion.md#linee-di-rilevazione) |
| Ingressi | Nome, tipo e zona di ogni ingresso | [Ingressi](05-instalacion.md#ingressi) |
| Timer delle uscite | Ritardi e sequenze dei relè | [Uscite](05-instalacion.md#timer-delle-uscite) |
| Zone antintrusione | Nome e dispositivi di ogni zona antintrusione | [Zone antintrusione](05-instalacion.md#zone-antintrusione) |
| Codici di accesso | Utenti e codici PIN | [Utenti](06-usuarios.md) |
| Zone wireless | Zone dei dispositivi wireless | [Wireless](07-inalambricos.md) |
| Disp. wireless | Abbinare e modificare dispositivi wireless | [Wireless](07-inalambricos.md#dispositivi-wireless) |
| Rete della centrale | WiFi della centrale | [Rete e avvisi](08-red-telegram.md) |
| Centrale su internet | Codice QR per aprire la centrale dal cellulare | [Rete e avvisi](08-red-telegram.md#centrale-su-internet) |
| Telegram | Avvisi tramite Telegram | [Rete e avvisi](08-red-telegram.md#telegram) |
| Report | Storico degli eventi | [Report](09-reportes.md) |
| Sistema | Informazioni tecniche del display e della centrale | [Manutenzione](09-reportes.md#sistema) |
| Lingua | Lingua del display | [Manutenzione](09-reportes.md#lingua) |
| Ripristino di fabbrica | Cancella tutta la configurazione della centrale | [Manutenzione](09-reportes.md#ripristino-di-fabbrica) |

**Indietro** riporta alla schermata principale.

## Come funzionano le schermate di impostazione

Tutte le schermate di impostazione si usano allo stesso modo:

1. All'apertura mostrano **Caricamento...** mentre richiedono i dati alla centrale. Quando arrivano, mostrano **Pronto**.
2. Modifica i campi che ti servono. Toccando un campo di testo compare la tastiera.
3. Tocca **Salva**. Lo stato passa a **Salvataggio...** e poi a **Salvato**.
4. Tocca **Chiudi** per tornare al menu.

!!! warning "Le modifiche non si salvano da sole"
    Se tocchi **Chiudi** senza **Salva**, le modifiche vanno perse.

### Schermate con più record

Linee, ingressi, uscite, zone e utenti mostrano **un record alla volta**. Il titolo indica quale stai vedendo, ad esempio *Linea 3 (3 di 8)*.

- **<** e **>** passano al record precedente o successivo.
- Puoi modificare più record e salvarli tutti insieme con un solo **Salva**.
- Se compare **Troppe modifiche: salvare a parti**, salva quanto fatto finora e prosegui.

### Messaggi di stato

| Messaggio | Cosa fare |
|---|---|
| Nessun dato dalla centrale, nuovo tentativo... | Attendere; il display riprova da solo |
| Nessuna modifica | Non c'è nulla di nuovo da salvare |
| Testo troppo lungo | Accorciare il testo del campo |
| Errore di salvataggio / Nessuna risposta al salvataggio | Verificare la connessione con la centrale e salvare di nuovo |
| Nessuna risposta: verificare la centrale | La centrale non risponde; vedi [Risoluzione dei problemi](10-problemas.md) |
