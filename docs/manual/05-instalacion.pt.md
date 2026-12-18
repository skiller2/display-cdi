---
title: 'Instalação: linhas, entradas e saídas'
orden: '05'
---

# Instalação: linhas, entradas e saídas

Estas telas definem como a instalação está montada. Normalmente são configuradas pelo instalador uma única vez. Veja antes [Como funcionam as telas de configuração](04-configuracion.md#como-funcionam-as-telas-de-configuracao).

## Geral

Dados da instalação. A tela é longa: deslize para baixo para ver todos os campos.

![Configuração geral](img/general.png)
<!-- CAPTURA: reemplazar img/general.png por foto real; agregar una segunda captura con la parte de abajo (notas e información) -->

| Campo | Descrição |
|---|---|
| Nome da instalação | Exibido na tela principal quando tudo está normal |
| Manuais do sistema em URL | Endereço web dos manuais do sistema |
| Planilha de extintores, mangueiras de incêndio e EFAISA | Endereço web da planilha de controle |
| Localização do equipamento | Onde o painel está instalado |
| URL cloud | Endereço do serviço na nuvem |
| Filtrar linhas | Ativa o filtro de detecção das linhas |
| Relé de corte | Habilita o relé de corte |
| Data e hora | Data e hora atuais da central (somente leitura) |
| Tipo de sistema | Quantidade de linhas e entradas do equipamento (somente leitura) |
| Notas | Texto livre para o pessoal da instalação |

No final é exibida informação técnica da central (memória e versão).

## Linhas de detecção

![Linhas de detecção](img/lineas.png)
<!-- CAPTURA: reemplazar img/lineas.png por foto real -->

| Campo | Descrição |
|---|---|
| Habilitar filtro de detecção | Aplica-se a **todas** as linhas. Um alarme ou falha só é confirmado se durar 5 segundos. Evita falsos alarmes por ruídos breves |
| Habilitada | Se desmarcada, a linha não é vigiada e não aparece na tela principal |
| Duplo sensoriamento | Modo de detecção por duplo sensor |
| Nome da linha | Nome exibido nas barras de alerta. Use nomes claros: *Depósito*, *Andar superior* |
| URL da câmera | Endereço de uma câmera associada à linha (opcional) |

## Entradas

![Entradas](img/entradas.png)
<!-- CAPTURA: reemplazar img/entradas.png por foto real; mostrar la lista desplegable de tipos abierta -->

| Campo | Descrição |
|---|---|
| Habilitada | Se desmarcada, a entrada é ignorada |
| Nome da entrada | Nome exibido nas barras de alerta |
| Tipo de entrada | Função da entrada: alarme, alarme técnico, falha, botão de descarga manual, etc. |
| Zona | Zona à qual pertence (conforme o tipo) |
| URL da câmera | Câmera associada (opcional) |

## Temporizadores de saídas

Configura quando e por quanto tempo cada relé de saída é ativado.

![Temporizadores de saídas](img/salidas.png)
<!-- CAPTURA: reemplazar img/salidas.png por foto real -->

| Campo | Descrição |
|---|---|
| Habilitada | Ativa o uso da saída |
| Nome da saída | Nome descritivo (*Sirene*, *Corte de gás*) |
| Atraso | Tempo de espera antes de ativar o relé |
| Permanência | Tempo em que o relé fica ativado |
| Sequência habilitada | Ativa um ciclo repetitivo (ligado / desligado) |
| Atraso seq. / Permanência seq. | Tempos de cada ciclo da sequência |
| Repetições | Quantidade de ciclos |

As saídas fixas são: Relé de alarme Risco 1, 2 e 3, e Relé de Roubo. Em equipamentos modulares também aparecem os relés dos módulos (*M_O1 - Relé 1*, etc.).

## Zonas de roubo

![Zonas de roubo](img/zonas-robo.png)
<!-- CAPTURA: reemplazar img/zonas-robo.png por foto real -->

| Campo | Descrição |
|---|---|
| Habilitada | Ativa a zona |
| Nome da zona | Nome exibido nos eventos |
| Dispositivos para ativar | Quantos dispositivos devem detectar para disparar o alarme (0 a 10) |
| URL da câmera | Câmera associada (opcional) |
