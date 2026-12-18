---
title: Access codes (users)
orden: '06'
---

# Access codes (users)

Defines who can operate the panel and at what level. The same users work for the display and for the panel's web page.

Menu: **Settings → Access codes**.

![Access codes](img/usuarios.png)
<!-- CAPTURA: reemplazar img/usuarios.png por foto real -->

| Field | Description |
|---|---|
| User name | Name shown in the keypad's user list |
| Access level | **Level 1**: Reset and Test. **Level 2**: also Settings |
| Access code | Numbers only, up to 11 digits |
| Show | Shows the code in clear text while you edit it |

## Add a user

1. Tap **Add user**.
2. Fill in name, level and code.
3. Tap **Save**.

## Delete a user

1. Use **<** and **>** to find the user.
2. Tap **Delete user**. The status shows **Deleted (Save pending)**.
3. Tap **Save** to confirm. If you close without saving, the user is not deleted.

## Rules

- There must always remain **at least one level 2 user**. Otherwise, the display shows **A level 2 user is missing** and does not save. This way nobody is left unable to enter Settings.
- All users need a name and a code.
- The number of users is limited. If **No more users fit** or **List too long: shorten or delete** appears, use shorter names or delete users that are no longer used.

!!! tip "Good practices"
    - Give each person their own user: the [reports](09-reportes.md) are clearer.
    - Reserve level 2 for the person in charge of the installation.
    - Change the codes when someone no longer needs access.
