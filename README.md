# RFC Generator (C)

Programa en C que genera el **RFC (Registro Federal de Contribuyentes)** mexicano para personas físicas a partir de los datos personales del usuario, aplicando las reglas oficiales del SAT.

> Proyecto académico — Ingeniería en Sistemas Computacionales, UVM.

## ¿Qué es el RFC?

El RFC es la clave fiscal que la autoridad mexicana (SAT) asigna a cada persona física o moral. Para personas físicas tiene 13 caracteres:

```
ABCD123456XXX
│   │      │
│   │      └── Homoclave (3 caracteres asignados por el SAT)
│   └── Fecha de nacimiento (AAMMDD)
└── 4 letras derivadas de nombre y apellidos
```

## Reglas implementadas

1. **Letra 1**: primera letra del apellido paterno.
2. **Letra 2**: primera vocal **interna** del apellido paterno (`X` si no tiene).
3. **Letra 3**: primera letra del apellido materno (`X` si no tiene).
4. **Letra 4**: primera letra del primer nombre.
5. Si el primer nombre es compuesto comenzando con **JOSÉ** o **MARÍA**, se usa el segundo nombre.
6. Si las 4 letras forman una **palabra altisonante** (lista oficial del SAT), la segunda letra se reemplaza por `X`.
7. La fecha de nacimiento se concatena en formato `AAMMDD`.
8. La **homoclave** (3 últimos caracteres) se reemplaza por `XXX` — este programa no implementa el algoritmo del SAT (es un ejercicio académico).

## Cómo compilar y correr

```bash
gcc rfc.c -o rfc
./rfc
```

## Ejemplo

```
=== Generador de RFC ===
Apellido paterno: Fernandez
Apellido materno: Trevino
Nombre(s): Javier
Fecha de nacimiento (YYYY MM DD): 2006 03 15

RFC generado: FETJ060315XXX
```

## Estructura del proyecto

```
rfc-generator-c/
├── rfc.c       # Código fuente
└── README.md   # Este archivo
```

## Limitaciones conocidas

- No calcula la **homoclave** real del SAT (requiere algoritmo propietario).
- No maneja caracteres especiales (Ñ, acentos) — asume entrada en ASCII puro.
- Solo personas físicas (no morales).

## Autor

Javier Fernández — Estudiante de Ing. en Sistemas Computacionales (UVM)
