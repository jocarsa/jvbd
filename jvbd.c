// jvbd.c
#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <limits.h>

static const char *RAIZ = "/var/jvbd";

/* ===================== AYUDA ===================== */

static void ayuda(void){
    fprintf(stderr,
        "Uso:\n"
        "  jvbd crear_bd <basedatos>\n"
        "  jvbd crear_coleccion <basedatos> <coleccion>\n"
        "  jvbd insertar <basedatos> <coleccion> <documento> \"<markdown>\"\n"
        "  jvbd leer <basedatos> <coleccion> <documento>\n"
    );
}

/* ===================== VALIDACIONES ===================== */

static int nombre_seguro(const char *s){
    if(!s || !*s) return 0;
    for(const unsigned char *p=(const unsigned char*)s; *p; p++){
        if((*p>='a' && *p<='z') ||
           (*p>='A' && *p<='Z') ||
           (*p>='0' && *p<='9') ||
           *p=='_' || *p=='-'){
            continue;
        }
        return 0;
    }
    if(strcmp(s, ".") == 0 || strcmp(s, "..") == 0) return 0;
    if(strstr(s, "..") != NULL) return 0;
    return 1;
}

/* ===================== DIRECTORIOS ===================== */

static int asegurar_directorio(const char *ruta){
    struct stat st;
    if(stat(ruta, &st) == 0){
        if(S_ISDIR(st.st_mode)) return 0;
        errno = ENOTDIR;
        return -1;
    }
    return mkdir(ruta, 0775);
}

/* ===================== CONSTRUCCIÓN DE RUTAS ===================== */

static int ruta_bd(char out[PATH_MAX], const char *bd){
    if(!nombre_seguro(bd)) return -1;
    return snprintf(out, PATH_MAX, "%s/%s", RAIZ, bd) < PATH_MAX ? 0 : -1;
}

static int ruta_coleccion(char out[PATH_MAX], const char *bd, const char *col){
    if(!nombre_seguro(bd) || !nombre_seguro(col)) return -1;
    return snprintf(out, PATH_MAX, "%s/%s/%s", RAIZ, bd, col) < PATH_MAX ? 0 : -1;
}

static int ruta_documento(char out[PATH_MAX], const char *bd, const char *col, const char *doc){
    if(!nombre_seguro(bd) || !nombre_seguro(col) || !nombre_seguro(doc)) return -1;
    return snprintf(out, PATH_MAX, "%s/%s/%s/%s.md", RAIZ, bd, col, doc) < PATH_MAX ? 0 : -1;
}

/* ===================== COMANDOS ===================== */

static int crear_bd(const char *bd){
    char ruta[PATH_MAX];
    if(ruta_bd(ruta, bd) != 0){
        fprintf(stderr, "Nombre de base de datos no válido.\n");
        return 2;
    }
    asegurar_directorio(RAIZ);
    if(asegurar_directorio(ruta) != 0){
        fprintf(stderr, "No se pudo crear la base de datos: %s\n", strerror(errno));
        return 1;
    }
    return 0;
}

static int crear_coleccion(const char *bd, const char *col){
    char rbd[PATH_MAX], rcol[PATH_MAX];
    if(ruta_bd(rbd, bd) != 0 || ruta_coleccion(rcol, bd, col) != 0){
        fprintf(stderr, "Nombre inválido.\n");
        return 2;
    }
    asegurar_directorio(RAIZ);
    asegurar_directorio(rbd);
    if(asegurar_directorio(rcol) != 0){
        fprintf(stderr, "No se pudo crear la colección: %s\n", strerror(errno));
        return 1;
    }
    return 0;
}

static int insertar_doc(const char *bd, const char *col, const char *doc, const char *contenido){
    char rbd[PATH_MAX], rcol[PATH_MAX], rdoc[PATH_MAX];
    if(ruta_bd(rbd, bd) != 0 || ruta_coleccion(rcol, bd, col) != 0 || ruta_documento(rdoc, bd, col, doc) != 0){
        fprintf(stderr, "Nombre inválido.\n");
        return 2;
    }
    asegurar_directorio(RAIZ);
    asegurar_directorio(rbd);
    asegurar_directorio(rcol);

    FILE *f = fopen(rdoc, "w");
    if(!f){
        fprintf(stderr, "No se pudo escribir el documento: %s\n", strerror(errno));
        return 1;
    }

    if(contenido) fputs(contenido, f);
    fputc('\n', f);
    fclose(f);
    return 0;
}

static int leer_doc(const char *bd, const char *col, const char *doc){
    char rdoc[PATH_MAX];
    if(ruta_documento(rdoc, bd, col, doc) != 0){
        fprintf(stderr, "Nombre inválido.\n");
        return 2;
    }
    FILE *f = fopen(rdoc, "r");
    if(!f){
        fprintf(stderr, "No se pudo leer el documento: %s\n", strerror(errno));
        return 1;
    }
    char buf[4096];
    while(fgets(buf, sizeof(buf), f)){
        fputs(buf, stdout);
    }
    fclose(f);
    return 0;
}

/* ===================== MAIN ===================== */

int main(int argc, char **argv){
    if(argc < 2){
        ayuda();
        return 2;
    }

    if(strcmp(argv[1], "crear_bd") == 0){
        if(argc != 3){ ayuda(); return 2; }
        return crear_bd(argv[2]);

    } else if(strcmp(argv[1], "crear_coleccion") == 0){
        if(argc != 4){ ayuda(); return 2; }
        return crear_coleccion(argv[2], argv[3]);

    } else if(strcmp(argv[1], "insertar") == 0){
        if(argc != 6){ ayuda(); return 2; }
        return insertar_doc(argv[2], argv[3], argv[4], argv[5]);

    } else if(strcmp(argv[1], "leer") == 0){
        if(argc != 5){ ayuda(); return 2; }
        return leer_doc(argv[2], argv[3], argv[4]);

    } else {
        fprintf(stderr, "Comando no reconocido.\n");
        ayuda();
        return 2;
    }
}

