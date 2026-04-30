/*
 * Generador de RFC (Registro Federal de Contribuyentes) — México
 *
 * Genera el RFC de una persona física a partir de:
 *   - Apellido paterno
 *   - Apellido materno
 *   - Nombre(s)
 *   - Fecha de nacimiento (YYYY-MM-DD)
 *
 * Reglas (según el SAT):
 *   1. Si el nombre comienza con "JOSE" o "MARIA" compuesto, se usa el segundo nombre.
 *   2. Las primeras 4 letras del RFC vienen de:
 *        a) Primera letra y primera vocal interna del apellido paterno.
 *        b) Primera letra del apellido materno (X si no tiene).
 *        c) Primera letra del primer nombre.
 *   3. Las siguientes 6 son la fecha de nacimiento en formato AAMMDD.
 *   4. La homoclave (3 últimos caracteres) la asigna el SAT y no se calcula
 *      de forma determinista en este programa académico — se usa "XXX".
 *   5. Si las primeras 4 letras forman una palabra altisonante, se reemplaza
 *      la segunda letra por "X" (ver lista PALABRAS_PROHIBIDAS).
 *
 * Uso: ./rfc
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_TEXT 64

/* Palabras altisonantes según el SAT — segunda letra se sustituye por X */
const char *PALABRAS_PROHIBIDAS[] = {
    "BACA","BAKA","BUEI","BUEY","CACA","CACO","CAGA","CAGO","CAKA","CAKO",
    "COGE","COJA","COJE","COJI","COJO","CULO","FETO","GUEY","JOTO","KACA",
    "KACO","KAGA","KAGO","KOGE","KOJO","KAKA","KULO","MAME","MAMO","MEAR",
    "MEAS","MEON","MIAR","MION","MOCO","MULA","PEDA","PEDO","PENE","PUTA",
    "PUTO","QULO","RATA","RUIN", NULL
};

/* Convierte una cadena a mayúsculas in-place */
void a_mayusculas(char *s) {
    for (; *s; ++s) *s = (char)toupper((unsigned char)*s);
}

/* Devuelve 1 si c es vocal (A, E, I, O, U) */
int es_vocal(char c) {
    return c == 'A' || c == 'E' || c == 'I' || c == 'O' || c == 'U';
}

/* Devuelve la primera vocal interna (después de la primera letra) o 'X' */
char primera_vocal_interna(const char *s) {
    if (strlen(s) < 2) return 'X';
    for (size_t i = 1; i < strlen(s); ++i) {
        if (es_vocal(s[i])) return s[i];
    }
    return 'X';
}

/* Verifica si las primeras 4 letras forman una palabra altisonante */
int es_palabra_prohibida(const char *cuatro) {
    for (int i = 0; PALABRAS_PROHIBIDAS[i] != NULL; ++i) {
        if (strcmp(cuatro, PALABRAS_PROHIBIDAS[i]) == 0) return 1;
    }
    return 0;
}

int main(void) {
    char apellido_paterno[MAX_TEXT];
    char apellido_materno[MAX_TEXT];
    char nombre[MAX_TEXT];
    int anio, mes, dia;

    printf("=== Generador de RFC ===\n");
    printf("Apellido paterno: ");
    if (!fgets(apellido_paterno, sizeof apellido_paterno, stdin)) return 1;
    apellido_paterno[strcspn(apellido_paterno, "\n")] = '\0';

    printf("Apellido materno (deje vacio si no tiene): ");
    if (!fgets(apellido_materno, sizeof apellido_materno, stdin)) return 1;
    apellido_materno[strcspn(apellido_materno, "\n")] = '\0';

    printf("Nombre(s): ");
    if (!fgets(nombre, sizeof nombre, stdin)) return 1;
    nombre[strcspn(nombre, "\n")] = '\0';

    printf("Fecha de nacimiento (YYYY MM DD): ");
    if (scanf("%d %d %d", &anio, &mes, &dia) != 3) {
        fprintf(stderr, "Fecha invalida.\n");
        return 1;
    }

    a_mayusculas(apellido_paterno);
    a_mayusculas(apellido_materno);
    a_mayusculas(nombre);

    /* Si el nombre comienza con JOSE o MARIA compuesto, usar el segundo nombre */
    char *nombre_usable = nombre;
    if ((strncmp(nombre, "JOSE ", 5) == 0 || strncmp(nombre, "MARIA ", 6) == 0)
        && strchr(nombre, ' ') != NULL) {
        nombre_usable = strchr(nombre, ' ') + 1;
    }

    char rfc[14] = {0};
    rfc[0] = apellido_paterno[0];
    rfc[1] = primera_vocal_interna(apellido_paterno);
    rfc[2] = (apellido_materno[0] != '\0') ? apellido_materno[0] : 'X';
    rfc[3] = nombre_usable[0];
    rfc[4] = '\0';

    if (es_palabra_prohibida(rfc)) {
        rfc[1] = 'X';
    }

    /* Fecha AAMMDD */
    char fecha[8];
    snprintf(fecha, sizeof fecha, "%02d%02d%02d", anio % 100, mes, dia);

    /* Concatenar fecha y homoclave */
    strcat(rfc, fecha);
    strcat(rfc, "XXX");

    printf("\nRFC generado: %s\n", rfc);
    printf("(Nota: los ultimos 3 caracteres son la homoclave que asigna el SAT.\n");
    printf(" Este programa los reemplaza por XXX por ser un ejercicio academico.)\n");
    return 0;
}
