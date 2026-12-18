---
title: Tela principal
orden: '02'
---

# Tela principal

É a tela que se vê sempre. Mostra **somente o que precisa de atenção**: se tudo está normal, a tela fica verde e limpa.

## Partes da tela

![Partes da tela principal](img/main-alarma.png)
<!-- CAPTURA: reemplazar img/main-alarma.png por foto real; ideal con flechas numeradas sobre cada parte -->

| Parte | O que mostra |
|---|---|
| **Alertas** e hora | Título e hora atual da central (HH:MM:SS) |
| **AUT / MAN** | Modo da central: **AUT** (verde) automático, **MAN** (vermelho) manual |
| Quatro botões | ACK, Reset, Test e Configuração. Ver [Comandos](03-comandos.md) |
| Lista de alertas | Uma barra para cada evento ativo |
| Cor de fundo | O estado mais grave do sistema |

## Cor de fundo

O fundo muda conforme o evento mais grave do momento:

| Fundo | Significa |
|---|---|
| 🟥 **Vermelho** | Há pelo menos um **alarme**, extinção ou roubo |
| 🟧 **Laranja** | Há um **pré-alarme** |
| 🟨 **Amarelo** | Há uma **falha** (linha aberta, em curto, bateria, alimentação...) |
| 🟩 **Verde** | Tudo normal, ou apenas avisos informativos (por exemplo, equipamento em teste) |
| ⬜ **Cinza** | Estado desconhecido: sem dados da central, ou um Reset acabou de ser enviado |

## Tudo normal

Sem eventos, a tela fica verde e mostra o nome da instalação e o texto **Equipamento normalizado**.

![Equipamento normalizado](img/main-normal.png)
<!-- CAPTURA: reemplazar img/main-normal.png por foto real en estado normal -->

## Barras de alerta

Cada barra mostra um ícone, o nome da linha ou entrada em negrito e, abaixo, o estado. As barras são ordenadas por gravidade (vermelho, laranja, amarelo, verde) e, dentro de cada cor, por nome. Se não couberem todas, deslize a lista para cima.

![Tela com falhas](img/main-falla.png)
<!-- CAPTURA: reemplazar img/main-falla.png por foto real con fallas -->

Aparecem apenas as linhas e entradas **habilitadas** que **não** estão em estado normal.

### Estados das linhas de detecção

| Cor | Estado |
|---|---|
| Vermelho | Alarme, alarme técnico, roubo, porta aberta, presença, temperatura, baixa pressão cilindro / rede, corte de fornecimento, evacuação |
| Laranja | Pré-alarme |
| Amarelo | Linha aberta, linha em curto, excluída |

### Estados das entradas

| Cor | Estado |
|---|---|
| Vermelho | Alarme, alarme técnico, botão de descarga manual (PDM), aborto |
| Amarelo | Falha, excluída |

### Estado geral do equipamento

Além das linhas e entradas, aparecem barras por problemas do próprio equipamento:

| Barra | Cor | Significa |
|---|---|---|
| Falha - Desconexão | Amarelo | Há um elemento desconectado |
| Falha - Fuga à terra | Amarelo | Foi detectada uma fuga à terra na fiação |
| Bateria - Falha NN% | Amarelo | Bateria com problema; mostra a carga |
| Alimentação - Falha | Amarelo | Falta a alimentação principal |
| Rede - Falha | Amarelo | A central perdeu a conexão de rede |
| M_I1, M_I2, M_O1, M_O2 - Desconexão | Amarelo | Um módulo de expansão não responde (somente equipamentos modulares) |
| Extinção | Vermelho | A extinção foi ativada |
| Equipamento em teste | Verde | A central está em modo de teste |

## Sem conexão com a central

Se o display deixar de receber dados da central por alguns segundos, aparece no topo a barra amarela **Sem conexão com a central** e o fundo fica cinza.

![Sem conexão com a central](img/main-sin-conexion.png)
<!-- CAPTURA: reemplazar img/main-sin-conexion.png por foto real -->

O display se reconecta sozinho quando a central volta a responder e recarrega os dados. Se a barra não desaparecer, veja [Solução de problemas](10-problemas.md#sem-conexao-com-a-central).

!!! danger "Importante"
    Enquanto **Sem conexão com a central** for exibido, o display **não** reflete o estado real do sistema. Verifique o painel CDI diretamente.
