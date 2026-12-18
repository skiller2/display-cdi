---
title: Rede, internet e Telegram
orden: '08'
---

# Rede, internet e Telegram

## Rede da central

Configura a conexão WiFi **da central** (não do display). Menu: **Configuração → Rede da central**.

![Rede da central](img/red.png)
<!-- CAPTURA: reemplazar img/red.png por foto real -->

**Rede WiFi**: a rede do edifício à qual a central se conecta.

| Campo | Descrição |
|---|---|
| SSID | Nome da rede WiFi |
| Senha | Senha da rede |

**AP WiFi**: rede própria criada pela central, para conectar-se diretamente a ela com um celular ou notebook.

| Campo | Descrição |
|---|---|
| Habilitada | Ativa a rede própria da central |
| SSID | Nome da rede própria (até 25 caracteres; a central acrescenta um sufixo) |
| Senha | Senha. Com segurança WPA2, **9 caracteres ou mais** |
| Segurança | **OPEN** (sem senha) ou **WPA2** (recomendado) |

**Mostrar senhas** mostra as senhas em texto claro enquanto você as edita.

!!! warning "Caracteres não permitidos"
    Em nomes e senhas não use aspas (`"`), barra invertida (`\`) nem `%`.

!!! tip "Cuidado ao alterar a rede"
    Se a senha ou o nome da rede forem digitados errado, a central perde a internet (e com isso o Telegram e o acesso remoto). Confira os dados com **Mostrar senhas** antes de salvar.

## Central na internet

Se a central tem conexão com a internet, este botão mostra um **código QR**. Escaneie-o com o celular para abrir a versão da central na internet.

<!-- CAPTURA PENDIENTE: img/qr.png — ventana con el código QR. Sacar foto del display real (el QR depende de cada central) -->
!!! info "Captura pendente"
    Janela emergente com o código QR da central.

Se o botão aparecer desabilitado, a central ainda não tem internet: confira a [Rede da central](#rede-da-central).

## Telegram

A central pode enviar avisos de eventos para um chat do Telegram. Menu: **Configuração → Telegram**.

![Telegram](img/telegram.png)
<!-- CAPTURA: reemplazar img/telegram.png por foto real -->

| Campo | Descrição |
|---|---|
| Habilitada | Ativa os avisos pelo Telegram |
| Token | Token do bot do Telegram |
| Chat ID | Identificador do chat ou grupo que recebe os avisos |
| Mostrar token | Mostra o token em texto claro enquanto você o edita |

O token e o Chat ID são fornecidos por quem administra o bot do Telegram. Para funcionar, a central precisa de internet.
