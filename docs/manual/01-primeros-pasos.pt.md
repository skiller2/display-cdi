---
title: Primeiros passos
orden: '01'
---

# Primeiros passos

## Ligação

Ao ligar, o display mostra uma tela inicial com uma barra de progresso enquanto se conecta à central e carrega os dados:

1. **Conectando à central...**: aguarda a primeira resposta da central.
2. **Carregando estado...**: estado geral do sistema.
3. **Carregando linhas e entradas...**: nomes e estado de cada linha e entrada.
4. **Carregando usuários...**: usuários habilitados para inserir códigos.

![Tela inicial](img/splash.png)
<!-- CAPTURA: reemplazar img/splash.png por foto real (incluye el logo, que no aparece en la imagen generada) -->

Ao terminar, passa sozinho para a [tela principal](02-pantalla-principal.md).

!!! tip "Um alarme nunca fica escondido"
    Se durante a inicialização chegar um alarme ou uma extinção, a tela inicial é interrompida e o estado é mostrado de imediato. O carregamento do restante dos dados continua em segundo plano.

## Uso da tela touchscreen

- **Tocar**: um toque curto com a ponta do dedo. Não precisa apertar forte.
- **Deslizar**: as listas longas (alertas, formulários de configuração) rolam arrastando para cima ou para baixo.
- **Escrever**: ao tocar num campo de texto aparece um teclado na tela.
- **Voltar**: nas telas de configuração, **Fechar** ou **Voltar** retorna à tela anterior.

## Tela apagada (economia de energia)

Se ninguém tocar no display por um tempo, a luz da tela se apaga. O equipamento **continua funcionando** normalmente: a central continua vigiando e o display continua recebendo eventos.

Para ligá-la, toque em qualquer lugar da tela.

!!! warning "Acorde a tela numa zona vazia"
    O toque que liga a tela também conta como toque normal. Para não apertar um botão sem querer, toque no centro da tela, longe dos botões da parte superior.

## Códigos de acesso (PIN)

As ações que alteram algo no sistema pedem um código:

| Nível | Pode |
|---|---|
| **Nível 1** | Resetar e fazer testes |
| **Nível 2** | Tudo o anterior e entrar em Configuração |

Aceitar um evento (**ACK**) não pede código.

Os usuários e seus códigos são administrados em [Códigos de acesso](06-usuarios.md). Se não souber o seu código, peça ao responsável pela instalação.

### Como inserir o código

1. Toque no botão da ação (por exemplo, Reset). Aparece o teclado numérico.
2. Escolha seu usuário na lista suspensa de cima.
3. Digite o código com os números. Cada número aparece como um ponto.
4. Toque em **✔** para confirmar.

![Teclado de código](img/pin.png)
<!-- CAPTURA: reemplazar img/pin.png por foto real del teclado PIN -->

- **⌫** apaga o último número.
- **✕** (canto superior direito) cancela e fecha o teclado.

Se o código estiver incorreto, ou o usuário não tiver o nível necessário, a borda do campo pisca em vermelho e o código é apagado para tentar de novo.

![Código incorreto](img/pin-error.png)
<!-- CAPTURA: reemplazar img/pin-error.png por foto real con el borde rojo -->
