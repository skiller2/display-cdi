---
title: Relatórios e manutenção
orden: '09'
---

# Relatórios e manutenção

## Relatórios

Histórico de eventos guardado na central. Menu: **Configuração → Relatórios**.

![Relatórios](img/reportes.png)
<!-- CAPTURA: reemplazar img/reportes.png por foto real -->

Cada linha tem:

| Coluna | Descrição |
|---|---|
| Data e hora | Quando o evento ocorreu |
| Origem | Linha, entrada ou zona que o gerou. *Sistema - Local* são ações feitas no painel ou no display; *Sistema - Remoto*, pela web |
| Estado | O que aconteceu: alarme, falha, aceitação, reset, test... |

As linhas de alarme são marcadas em vermelho e as de falha em amarelo.

Os relatórios são exibidos de 15 em 15, do mais novo ao mais antigo:

- **Antigos >** mostra os 15 anteriores.
- **< Novos** volta em direção aos mais recentes.
- **Atualizar** recomeça a partir do mais novo.

Se aparecer **Sem resposta: tocar em Atualizar**, toque em **Atualizar**.

## Sistema

Informação técnica do display (**TELA**) e da central (**CENTRAL**): versão, tempo ligado, memória, rede, hora, motivo da última reinicialização. Serve principalmente ao serviço técnico. Menu: **Configuração → Sistema**.

![Informação do sistema](img/sistema.png)
<!-- CAPTURA: reemplazar img/sistema.png por foto real (la imagen generada no tiene datos) -->

Se ligar para o serviço técnico, tenha esta tela à mão: podem pedir a versão ou o motivo da última reinicialização.

## Idioma

Muda o idioma do display: **Español**, **English**, **Português** ou **Italiano**. Menu: **Configuração → Idioma**.

![Seleção de idioma](img/idioma.png)
<!-- CAPTURA: reemplazar img/idioma.png por foto real -->

Ao escolher um idioma, o display reinicia e volta no novo idioma. **Cancelar** fecha sem alterações. O idioma da central e da web não muda.

## Padrão de fábrica

!!! danger "Apaga toda a configuração"
    Restaura a **central** aos valores de fábrica: são apagados usuários, WiFi, Telegram e o restante da configuração. Não pode ser desfeito.

Menu: **Configuração → Padrão de fábrica** (botão vermelho).

![Confirmação de padrão de fábrica](img/fabrica.png)
<!-- CAPTURA: reemplazar img/fabrica.png por foto real -->

1. Toque em **Padrão de fábrica**. O display pergunta **Tem certeza?**
2. Toque em **Sim** para continuar ou **Não** para cancelar.
3. O display mostra **Enviando...**, depois **Central reiniciando...** e, quando a central volta, **Central conectada**. Não há percentual de progresso: aguarde sem tocar.
4. Ao terminar aparece um visto e retorna-se à tela principal.

<!-- CAPTURA PENDIENTE: img/fabrica-progreso.png — animación de restauración en curso y tilde final -->
!!! info "Captura pendente"
    Tela de restauração em andamento (animação) e visto de conclusão.

Se aparecer **Erro ao restaurar** ou **A central não voltou: verificar**, confira o painel e tente novamente.

Após restaurar, os códigos de acesso voltam aos de fábrica: peça-os ao instalador e troque-os o quanto antes.
