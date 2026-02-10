# JVBD — Motor de Bases de Datos en Markdown

## Descripción general

**JVBD** es un motor de bases de datos documental minimalista, diseñado para almacenar información estructurada y semiestructurada utilizando **Markdown como formato de persistencia**, y **el sistema de archivos como backend**.

El objetivo del proyecto es **entender y controlar todo el ciclo del dato**, desde su almacenamiento físico hasta su lectura, sin depender de motores de bases de datos tradicionales.

JVBD está escrito en **C**, funciona como una **herramienta de línea de comandos**, y organiza los datos siguiendo una jerarquía clara y explícita:

- Bases de datos → directorios
- Colecciones → subdirectorios
- Documentos → archivos Markdown (`.md`)

El motor **no interpreta el contenido Markdown**: lo trata como texto, permitiendo máxima flexibilidad y compatibilidad con editores, sistemas de control de versiones y flujos de trabajo basados en archivos.

---

## Filosofía del proyecto

JVBD se basa en los siguientes principios:

- **Simplicidad**: no hay capas ocultas ni formatos binarios
- **Transparencia**: todo está en el sistema de archivos
- **Control total**: el usuario sabe dónde y cómo se guarda cada dato
- **Formato humano**: Markdown como lenguaje de persistencia
- **Didáctico**: ideal para aprendizaje, experimentación y prototipado

Este proyecto **no pretende competir** con motores como MySQL, PostgreSQL o MongoDB, sino **servir como motor conceptual y educativo**, y como base para experimentos más avanzados.

---

## Estructura en disco

Todos los datos se almacenan bajo el directorio raíz:

```

/var/jvbd

```

La estructura interna es la siguiente:

```

/var/jvbd
└── basedatos
└── coleccion
└── documento.md

```

Ejemplo real:

```

/var/jvbd
└── empresa
├── clientes
│   ├── cliente1.md
│   └── cliente2.md
└── facturas
└── factura1.md

````

---

## Requisitos

- Sistema operativo tipo Unix (Linux recomendado)
- Compilador `gcc`
- Permisos de escritura sobre `/var/jvbd`  
  (o ejecución con `sudo`)

---

## Compilación

Desde la raíz del repositorio:

```bash
gcc -O2 -Wall -Wextra jvbd.c -o jvbd
````

Opcionalmente, instalar en el sistema:

```bash
sudo install -m 0755 jvbd /usr/local/bin/jvbd
```

---

## Preparación del entorno

Crear el directorio raíz de datos y asignar permisos al usuario actual:

```bash
sudo mkdir -p /var/jvbd
sudo chown -R "$USER":"$USER" /var/jvbd
```

---

# Manual del lenguaje JVBD (conector CLI)

Este apartado describe **el lenguaje de comandos** que define la interfaz de JVBD.
Todos los comandos se ejecutan con el binario `jvbd`.

---

## 1. Crear una base de datos

Crea una nueva base de datos (directorio).

```bash
jvbd crear_bd <basedatos>
```

Ejemplo:

```bash
jvbd crear_bd empresa
```

Resultado en disco:

```
/var/jvbd/empresa/
```

---

## 2. Crear una colección

Crea una colección dentro de una base de datos.

```bash
jvbd crear_coleccion <basedatos> <coleccion>
```

Ejemplo:

```bash
jvbd crear_coleccion empresa clientes
```

Resultado:

```
/var/jvbd/empresa/clientes/
```

---

## 3. Insertar un documento

Crea o sobrescribe un documento Markdown dentro de una colección.

```bash
jvbd insertar <basedatos> <coleccion> <documento> "<contenido_markdown>"
```

Notas importantes:

* El nombre del documento **no debe incluir la extensión**
* El motor crea automáticamente `<documento>.md`
* También se acepta `documento.md` (se normaliza internamente)

Ejemplo:

```bash
jvbd insertar empresa clientes cliente1 "# cliente1
---
nombre: Jose Vicente
email: jose@example.com
---
Contenido libre en Markdown"
```

Resultado:

```
/var/jvbd/empresa/clientes/cliente1.md
```

---

## 4. Leer un documento

Muestra por salida estándar el contenido completo del documento.

```bash
jvbd leer <basedatos> <coleccion> <documento>
```

Ejemplo:

```bash
jvbd leer empresa clientes cliente1
```

Salida:

```markdown
# cliente1
---
nombre: Jose Vicente
email: jose@example.com
---
Contenido libre en Markdown
```

---

## 5. Listar todas las bases de datos

Muestra todas las bases de datos disponibles en el gestor.

```bash
jvbd listar_bds
```

Ejemplo de salida:

```text
empresa
blog
escuela
```

---

## 6. Listar colecciones de una base de datos

```bash
jvbd listar_colecciones <basedatos>
```

Ejemplo:

```bash
jvbd listar_colecciones empresa
```

Salida:

```text
clientes
facturas
proveedores
```

---

## 7. Listar documentos de una colección

Muestra todos los documentos Markdown de una colección (sin extensión).

```bash
jvbd listar_documentos <basedatos> <coleccion>
```

Ejemplo:

```bash
jvbd listar_documentos empresa facturas
```

Salida:

```text
factura1
factura2
factura2024
```

Estos nombres pueden usarse directamente con el comando `leer`.

---

## Reglas de nombres

Por razones de seguridad y portabilidad:

* Solo se permiten caracteres:

  * letras (`a-z`, `A-Z`)
  * números (`0-9`)
  * guion (`-`)
  * guion bajo (`_`)
* No se permiten espacios ni puntos
* No se permiten rutas relativas (`..`)

---

## Estado del proyecto

JVBD es un proyecto **experimental y educativo**, en evolución activa.

Funcionalidades actuales:

* Creación y lectura de documentos
* Listados jerárquicos
* Persistencia en Markdown
* Controlador en C
* Interfaz CLI en español

---

## Próximas extensiones previstas

* Inserción desde `stdin`
* Borrado de documentos, colecciones y bases de datos
* Metadatos automáticos (fecha, autor, hash)
* Índices simples sobre encabezados o frontmatter
* Conectores de alto nivel (Python, PHP)
* Modo servidor

---

## Autoría y propósito

Este proyecto forma parte de una línea de trabajo orientada a:

* Aprendizaje profundo de sistemas
* Arquitectura de motores de datos
* Diseño de lenguajes de acceso a información
* Experimentación controlada y transparente

---

**JVBD**
*Bases de datos que se pueden leer con un editor de texto.*




