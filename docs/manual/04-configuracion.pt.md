---
title: Configuração
orden: '04'
---

# Configuração

Pelo display é possível configurar quase tudo o que se configura pela página web da central. Para entrar: botão da **engrenagem azul** na tela principal e código de **nível 2**.

![Menu de configuração](img/config.png)
<!-- CAPTURA: reemplazar img/config.png por foto real del menú -->

| Botão | Para que serve | Capítulo |
|---|---|---|
| Geral | Nome da instalação, localização, notas, opções gerais | [Geral](05-instalacion.md#geral) |
| Linhas de detec. | Nome, habilitação e modo de cada linha | [Linhas](05-instalacion.md#linhas-de-deteccao) |
| Entradas | Nome, tipo e zona de cada entrada | [Entradas](05-instalacion.md#entradas) |
| Timers de saídas | Atrasos e sequências dos relés | [Saídas](05-instalacion.md#temporizadores-de-saidas) |
| Zonas de roubo | Nome e dispositivos de cada zona de roubo | [Zonas de roubo](05-instalacion.md#zonas-de-roubo) |
| Códigos de acesso | Usuários e códigos PIN | [Usuários](06-usuarios.md) |
| Zonas sem fio | Zonas dos dispositivos sem fio | [Sem fio](07-inalambricos.md) |
| Disp. sem fio | Emparelhar e editar dispositivos sem fio | [Sem fio](07-inalambricos.md#dispositivos-sem-fio) |
| Rede da central | WiFi da central | [Rede e avisos](08-red-telegram.md) |
| Central na internet | Código QR para abrir a central pelo celular | [Rede e avisos](08-red-telegram.md#central-na-internet) |
| Telegram | Avisos pelo Telegram | [Rede e avisos](08-red-telegram.md#telegram) |
| Relatórios | Histórico de eventos | [Relatórios](09-reportes.md) |
| Sistema | Informação técnica do display e da central | [Manutenção](09-reportes.md#sistema) |
| Idioma | Idioma do display | [Manutenção](09-reportes.md#idioma) |
| Padrão de fábrica | Apaga toda a configuração da central | [Manutenção](09-reportes.md#padrao-de-fabrica) |

**Voltar** retorna à tela principal.

## Como funcionam as telas de configuração

Todas as telas de configuração são usadas da mesma forma:

1. Ao abrir, mostram **Carregando...** enquanto pedem os dados à central. Quando chegam, mostram **Pronto**.
2. Modifique os campos necessários. Ao tocar num campo de texto aparece o teclado.
3. Toque em **Salvar**. O estado passa para **Salvando...** e depois **Salvo**.
4. Toque em **Fechar** para voltar ao menu.

!!! warning "As alterações não são salvas sozinhas"
    Se tocar em **Fechar** sem **Salvar**, as alterações são perdidas.

### Telas com vários registros

Linhas, entradas, saídas, zonas e usuários mostram **um registro por vez**. O título indica qual você está vendo, por exemplo *Linha 3 (3 de 8)*.

- **<** e **>** passam ao registro anterior ou seguinte.
- Pode alterar vários registros e salvar todos juntos com um único **Salvar**.
- Se aparecer **Muitas alterações: salvar por partes**, salve o que foi feito até agora e continue.

### Mensagens de estado

| Mensagem | O que fazer |
|---|---|
| Sem dados da central, tentando novamente... | Aguardar; o display tenta de novo sozinho |
| Sem alterações | Não há nada novo para salvar |
| Texto muito longo | Encurtar o texto do campo |
| Erro ao salvar / Sem resposta ao salvar | Verificar a conexão com a central e salvar novamente |
| Sem resposta: verificar a central | A central não responde; veja [Solução de problemas](10-problemas.md) |
