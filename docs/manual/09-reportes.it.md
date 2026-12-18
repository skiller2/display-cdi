---
title: Report e manutenzione
orden: '09'
---

# Report e manutenzione

## Report

Storico degli eventi salvato nella centrale. Menu: **Impostazioni → Report**.

![Report](img/reportes.png)
<!-- CAPTURA: reemplazar img/reportes.png por foto real -->

Ogni riga ha:

| Colonna | Descrizione |
|---|---|
| Data e ora | Quando è avvenuto l'evento |
| Origine | Linea, ingresso o zona che lo ha generato. *Sistema - Locale* sono azioni fatte sul pannello o sul display; *Sistema - Remoto*, dal web |
| Stato | Cosa è successo: allarme, guasto, accettazione, reset, test... |

Le righe di allarme sono contrassegnate in rosso e quelle di guasto in giallo.

I report vengono mostrati a gruppi di 15, dal più recente al più vecchio:

- **Vecchi >** mostra i 15 precedenti.
- **< Nuovi** torna verso i più recenti.
- **Aggiorna** ricomincia dal più recente.

Se compare **Nessuna risposta: toccare Aggiorna**, tocca **Aggiorna**.

## Sistema

Informazioni tecniche del display (**SCHERMO**) e della centrale (**CENTRALE**): versione, tempo di accensione, memoria, rete, ora, motivo dell'ultimo riavvio. Serve soprattutto all'assistenza tecnica. Menu: **Impostazioni → Sistema**.

![Informazioni di sistema](img/sistema.png)
<!-- CAPTURA: reemplazar img/sistema.png por foto real (la imagen generada no tiene datos) -->

Se chiami l'assistenza tecnica, tieni a portata di mano questa schermata: potrebbero chiederti la versione o il motivo dell'ultimo riavvio.

## Lingua

Cambia la lingua del display: **Español**, **English**, **Português** o **Italiano**. Menu: **Impostazioni → Lingua**.

![Selezione della lingua](img/idioma.png)
<!-- CAPTURA: reemplazar img/idioma.png por foto real -->

Scegliendo una lingua, il display si riavvia e torna nella nuova lingua. **Annulla** chiude senza modifiche. La lingua della centrale e del web non cambia.

## Ripristino di fabbrica

!!! danger "Cancella tutta la configurazione"
    Riporta la **centrale** ai valori di fabbrica: vengono cancellati utenti, WiFi, Telegram e il resto della configurazione. Non si può annullare.

Menu: **Impostazioni → Ripristino di fabbrica** (pulsante rosso).

![Conferma del ripristino di fabbrica](img/fabrica.png)
<!-- CAPTURA: reemplazar img/fabrica.png por foto real -->

1. Tocca **Ripristino di fabbrica**. Il display chiede **Sei sicuro?**
2. Tocca **Sì** per continuare o **No** per annullare.
3. Il display mostra **Invio...**, poi **Riavvio della centrale...** e, quando la centrale torna, **Centrale connessa**. Non c'è una percentuale di avanzamento: attendi senza toccare.
4. Al termine compare una spunta e si torna alla schermata principale.

<!-- CAPTURA PENDIENTE: img/fabrica-progreso.png — animación de restauración en curso y tilde final -->
!!! info "Schermata in sospeso"
    Schermata di ripristino in corso (animazione) e spunta di completamento.

Se compare **Errore durante il ripristino** o **La centrale non è tornata: verificare**, controlla il pannello e riprova.

Dopo il ripristino, i codici di accesso tornano a quelli di fabbrica: chiedili all'installatore e cambiali il prima possibile.
