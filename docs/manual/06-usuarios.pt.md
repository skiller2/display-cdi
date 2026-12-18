---
title: Códigos de acesso (usuários)
orden: '06'
---

# Códigos de acesso (usuários)

Define quem pode operar o painel e com qual nível. Os mesmos usuários valem para o display e para a página web da central.

Menu: **Configuração → Códigos de acesso**.

![Códigos de acesso](img/usuarios.png)
<!-- CAPTURA: reemplazar img/usuarios.png por foto real -->

| Campo | Descrição |
|---|---|
| Nome de usuário | Nome exibido na lista do teclado de código |
| Nível de acesso | **Nível 1**: Reset e Test. **Nível 2**: também Configuração |
| Código de acesso | Somente números, até 11 dígitos |
| Mostrar | Mostra o código em texto claro enquanto você o edita |

## Adicionar um usuário

1. Toque em **Adicionar usuário**.
2. Preencha nome, nível e código.
3. Toque em **Salvar**.

## Excluir um usuário

1. Com **<** e **>** procure o usuário.
2. Toque em **Excluir usuário**. O estado indica **Excluído (falta Salvar)**.
3. Toque em **Salvar** para confirmar. Se fechar sem salvar, o usuário não é apagado.

## Regras

- Sempre deve restar **pelo menos um usuário de nível 2**. Caso contrário, o display mostra **Falta um usuário nível 2** e não salva. Assim ninguém fica sem poder entrar em Configuração.
- Todos os usuários precisam de nome e código.
- A quantidade de usuários é limitada. Se aparecer **Não cabem mais usuários** ou **Lista muito longa: encurtar ou excluir**, use nomes mais curtos ou exclua usuários que já não sejam usados.

!!! tip "Boas práticas"
    - Dê a cada pessoa seu próprio usuário: os [relatórios](09-reportes.md) ficam mais claros.
    - Reserve o nível 2 para o responsável pela instalação.
    - Troque os códigos quando alguém deixar de ter acesso.
