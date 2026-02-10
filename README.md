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

```bash
jvbd crear_bd <basedatos>
```

Ejemplo:

```bash
jvbd crear_bd empresa
```

---

## 2. Crear una colección

```bash
jvbd crear_coleccion <basedatos> <coleccion>
```

Ejemplo:

```bash
jvbd crear_coleccion empresa clientes
```

---

## 3. Insertar un documento

```bash
jvbd insertar <basedatos> <coleccion> <documento> "<contenido_markdown>"
```

Notas importantes:

* El nombre del documento **no debe incluir la extensión**
* El motor crea automáticamente `<documento>.md`
* También se acepta `documento.md` (se normaliza internamente)

---

## 4. Leer un documento

```bash
jvbd leer <basedatos> <coleccion> <documento>
```

---

## 5. Listar todas las bases de datos

```bash
jvbd listar_bds
```

---

## 6. Listar colecciones de una base de datos

```bash
jvbd listar_colecciones <basedatos>
```

---

## 7. Listar documentos de una colección

```bash
jvbd listar_documentos <basedatos> <coleccion>
```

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

# Conector oficial para Python (librería `jvbdpy`)

Además del uso directo por línea de comandos, JVBD dispone de un **conector oficial para Python**, implementado como **librería importable**, que permite utilizar el motor desde aplicaciones Python de forma natural y estructurada.

La librería **no reimplementa el motor**, sino que actúa como **cliente del binario `jvbd`**, manteniendo una única fuente de verdad.

---

## Filosofía del conector Python

* El motor en C sigue siendo el núcleo del sistema
* Python actúa como **capa de alto nivel**
* No hay duplicación de lógica
* El backend sigue siendo Markdown + sistema de archivos
* La API Python refleja fielmente el lenguaje JVBD

---

## Estructura de la librería Python

Dentro del repositorio:

```
python/
├── pyproject.toml
└── src/
    └── jvbdpy/
        ├── __init__.py
        ├── client.py
        └── errors.py
```

---

## Instalación del conector Python (modo desarrollo)

Desde el directorio `python/`:

```bash
pip install -e .
```

El binario `jvbd` debe estar:

* en el `PATH`, **o**
* accesible mediante ruta explícita

---

## Uso básico desde Python

```python
from jvbdpy import JVBDClient

db = JVBDClient(bin_path="jvbd")  # o "./jvbd" si no está instalado

db.crear_bd("empresa")
db.crear_coleccion("empresa", "facturas")

db.insertar(
    "empresa",
    "facturas",
    "factura1",
    "# factura1\n\nContenido en Markdown"
)

contenido = db.leer("empresa", "facturas", "factura1")
print(contenido)

print(db.listar_bds())
print(db.listar_colecciones("empresa"))
print(db.listar_documentos("empresa", "facturas"))
```

---

## API expuesta por `JVBDClient`

Métodos principales:

* `crear_bd(bd)`
* `crear_coleccion(bd, coleccion)`
* `insertar(bd, coleccion, documento, markdown)`
* `leer(bd, coleccion, documento) -> str`
* `listar_bds() -> list[str]`
* `listar_colecciones(bd) -> list[str]`
* `listar_documentos(bd, coleccion) -> list[str]`

Utilidades:

* `existe_bd(bd) -> bool`
* `existe_coleccion(bd, coleccion) -> bool`
* `existe_documento(bd, coleccion, documento) -> bool`

Errores:

* `JVBDError`
* `JVBDCommandError`

---

## Casos de uso del conector Python

* Scripts de automatización
* Backends ligeros (Flask, FastAPI)
* Herramientas educativas
* Prototipos rápidos
* Puente entre Markdown y aplicaciones

---

## Estado del proyecto

JVBD es un proyecto **experimental y educativo**, en evolución activa.

Funcionalidades actuales:

* Motor de bases de datos en C
* Persistencia en Markdown
* Lenguaje CLI en español
* Listado jerárquico de datos
* Conector oficial para Python

---

## Próximas extensiones previstas

* Inserción desde `stdin`
* Borrado de documentos, colecciones y bases de datos
* Metadatos automáticos (fecha, autor, hash)
* Índices simples sobre encabezados o frontmatter
* Conector PHP
* Modo servidor
* Compilación como librería compartida (`.so`) para integración directa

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


