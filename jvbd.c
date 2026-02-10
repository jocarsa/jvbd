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
#include <dirent.h>

static const char *RAIZ = "/var/jvbd";

/* ===================== AYUDA ===================== */

static void ayuda(void){
    fprintf(stderr,
        "Uso:\n"
        "  jvbd crear_bd <basedatos>\n"
        "  jvbd crear_coleccion <basedatos> <coleccion>\n"
        "  jvbd insertar <basedatos> <coleccion> <documento> \"<markdown>\"\n"
        "  jvbd leer <basedatos> <coleccion> <documento>\n"
        "  jvbd listar_bds\n"
        "  jvbd listar_colecciones <basedatos>\n"
        "  jvbd listar_documentos <basedatos> <coleccion>\n"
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

/* Acepta "factura1" o "factura1.md" -> "factura1" */
static void normalizar_doc(char *out, size_t outsz, const char *doc){
    snprintf(out, outsz, "%s", doc ? doc : "");
    size_t n = strlen(out);
    if(n > 3 && strcmp(out + (n - 3), ".md") == 0){
        out[n - 3] = '\0';
    }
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

/* ===================== LISTADOS ===================== */

static int es_directorio(const char *ruta){
    struct stat st;
    if(stat(ruta, &st) != 0) return 0;
    return S_ISDIR(st.st_mode);
}

static int es_fichero(const char *ruta){
    struct stat st;
    if(stat(ruta, &st) != 0) return 0;
    return S_ISREG(st.st_mode);
}

static int listar_directorios_en(const char *ruta_base){
    DIR *d = opendir(ruta_base);
    if(!d){
        fprintf(stderr, "No se pudo abrir '%s': %s\n", ruta_base, strerror(errno));
        return 1;
    }

    struct dirent *e;
    while((e = readdir(d)) != NULL){
        if(strcmp(e->d_name, ".") == 0 || strcmp(e->d_name, "..") == 0) continue;

        char ruta[PATH_MAX];
        if(snprintf(ruta, PATH_MAX, "%s/%s", ruta_base, e->d_name) >= PATH_MAX) continue;

        if(es_directorio(ruta)){
            puts(e->d_name);
        }
    }

    closedir(d);
    return 0;
}

static int listar_documentos_md_en(const char *ruta_base){
    DIR *d = opendir(ruta_base);
    if(!d){
        fprintf(stderr, "No se pudo abrir '%s': %s\n", ruta_base, strerror(errno));
        return 1;
    }

    struct dirent *e;
    while((e = readdir(d)) != NULL){
        if(strcmp(e->d_name, ".") == 0 || strcmp(e->d_name, "..") == 0) continue;

        char ruta[PATH_MAX];
        if(snprintf(ruta, PATH_MAX, "%s/%s", ruta_base, e->d_name) >= PATH_MAX) continue;

        if(!es_fichero(ruta)) continue;

        // Solo .md
        size_t n = strlen(e->d_name);
        if(n > 3 && strcmp(e->d_name + (n - 3), ".md") == 0){
            // imprime SIN extensión (más limpio para usar con "leer")
            char nombre[NAME_MAX];
            snprintf(nombre, sizeof(nombre), "%s", e->d_name);
            nombre[n - 3] = '\0';
            puts(nombre);
        }
    }

    closedir(d);
    return 0;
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

static int insertar_doc(const char *bd, const char *col, const char *doc_in, const char *contenido){
    char doc[256];
    normalizar_doc(doc, sizeof(doc), doc_in);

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
    if(!contenido || (contenido[0] && contenido[strlen(contenido)-1] != '\n')) fputc('\n', f);
    fclose(f);
    return 0;
}

static int leer_doc(const char *bd, const char *col, const char *doc_in){
    char doc[256];
    normalizar_doc(doc, sizeof(doc), doc_in);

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

static int listar_bds(void){
    // Si no existe la raíz, no hay nada que listar
    if(!es_directorio(RAIZ)){
        // Silencioso o informativo; aquí lo dejo informativo
        fprintf(stderr, "No existe '%s' (no hay bases de datos aún).\n", RAIZ);
        return 0;
    }
    return listar_directorios_en(RAIZ);
}

static int listar_colecciones(const char *bd){
    char rbd[PATH_MAX];
    if(ruta_bd(rbd, bd) != 0){
        fprintf(stderr, "Nombre de base de datos no válido.\n");
        return 2;
    }
    if(!es_directorio(rbd)){
        fprintf(stderr, "La base de datos no existe: %s\n", bd);
        return 1;
    }
    return listar_directorios_en(rbd);
}

static int listar_documentos(const char *bd, const char *col){
    char rcol[PATH_MAX];
    if(ruta_coleccion(rcol, bd, col) != 0){
        fprintf(stderr, "Nombre inválido.\n");
        return 2;
    }
    if(!es_directorio(rcol)){
        fprintf(stderr, "La colección no existe: %s/%s\n", bd, col);
        return 1;
    }
    return listar_documentos_md_en(rcol);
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

    } else if(strcmp(argv[1], "listar_bds") == 0){
        if(argc != 2){ ayuda(); return 2; }
        return listar_bds();

    } else if(strcmp(argv[1], "listar_colecciones") == 0){
        if(argc != 3){ ayuda(); return 2; }
        return listar_colecciones(argv[2]);

    } else if(strcmp(argv[1], "listar_documentos") == 0){
        if(argc != 4){ ayuda(); return 2; }
        return listar_documentos(argv[2], argv[3]);

    } else {
        fprintf(stderr, "Comando no reconocido.\n");
        ayuda();
        return 2;
    }
}

