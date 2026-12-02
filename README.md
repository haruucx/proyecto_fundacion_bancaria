# Fundación Colombia Solidaria
## Guía técnica del código fuente

Sistema de consola desarrollado en **C (estándar C11)** para administrar personas, empresas donantes, entidades beneficiarias, departamentos, municipios y donaciones de la Fundación Colombia Solidaria.

Este documento explica cómo está organizado el programa, qué estructuras de datos utiliza, para qué sirve cada módulo y cuáles son las funciones implementadas en la rama `v7`.

---

## 1. Tecnologías y conceptos utilizados

- **Lenguaje:** C11.
- **Compilador:** GCC (por ejemplo, MSYS2 UCRT64).
- **Interfaz:** consola de Windows.
- **Persistencia:** archivos de texto `.txt`.
- **Estructuras:** `struct` para representar los registros.
- **Colecciones:** arreglos de estructuras con capacidad máxima definida por `MAX`.
- **Búsqueda:** recorridos secuenciales de arreglos.
- **Validación:** funciones auxiliares reutilizadas entre módulos.
- **Archivos:** funciones de la biblioteca estándar `stdio.h`, como `fopen`, `fgets`, `fprintf` y `fclose`.

El proyecto no utiliza una base de datos SQL. Los registros se conservan en archivos de texto ubicados en la carpeta desde la que se ejecuta el programa.

## 2. Organización de archivos

| Archivo | Responsabilidad |
|---|---|
| `main.c` | Punto de entrada. Ejecuta el menú principal. |
| `estructuras.h` | Define las estructuras y la capacidad máxima de los arreglos. |
| `funciones.c` / `funciones.h` | Lectura de datos, validaciones, cancelación y menús por perfil. |
| `archivos.c` / `archivos.h` | Lectura, escritura, carga y comprobación de los archivos TXT. |
| `personas.c` / `personas.h` | Registro, consulta, modificación y listado de personas. |
| `empresas.c` / `empresas.h` | Registro, consulta, modificación y listado de empresas donantes. |
| `entidades.c` / `entidades.h` | Registro, consulta, modificación y listado de entidades beneficiarias. |
| `departamentos.c` / `departamentos.h` | Gestión de departamentos. |
| `municipios.c` / `municipios.h` | Gestión de municipios y su relación con departamentos. |
| `donaciones.c` / `donaciones.h` | Registro de donaciones, validación del donante y desglose. |
| `ejecutar.bat` | Compilación y ejecución en Windows, si está configurado en el equipo. |

Los archivos `.h` contienen declaraciones que permiten que los módulos compartan funciones. Los archivos `.c` contienen las implementaciones.

## 3. Estructuras de datos

Todas las estructuras se encuentran en `estructuras.h`. El valor `MAX` establece en **100** la cantidad máxima de registros que puede cargar cada arreglo.

### `struct Persona`

Representa a una persona que puede realizar donaciones.

| Campo | Tipo | Uso |
|---|---|---|
| `cedula` | `char[20]` | Identificador de la persona. |
| `nombre` | `char[60]` | Nombre completo. |
| `municipio` | `char[10]` | Código del municipio de residencia. |
| `telefono` | `char[20]` | Número de contacto. |

### `struct Empresa`

Representa una empresa que puede realizar donaciones.

| Campo | Tipo | Uso |
|---|---|---|
| `nit` | `char[20]` | Identificador tributario. |
| `razonSocial` | `char[60]` | Nombre o razón social. |
| `sector` | `char[40]` | Sector económico. |
| `municipio` | `char[10]` | Código del municipio. |

### `struct Entidad`

Representa una organización beneficiaria que recibe ayudas.

| Campo | Tipo | Uso |
|---|---|---|
| `nit` | `char[20]` | Identificador tributario. |
| `nombre` | `char[60]` | Nombre de la entidad. |
| `municipio` | `char[10]` | Código del municipio. |
| `tipoAyuda` | `char[50]` | Tipo de ayuda que requiere o recibe. |
| `representante` | `char[60]` | Nombre del representante. |

### `struct Departamento`

| Campo | Tipo | Uso |
|---|---|---|
| `codigo` | `char[10]` | Código del departamento. |
| `nombre` | `char[40]` | Nombre del departamento. |

### `struct Municipio`

| Campo | Tipo | Uso |
|---|---|---|
| `codigo` | `char[10]` | Código del municipio. |
| `nombre` | `char[40]` | Nombre del municipio. |
| `departamento` | `char[10]` | Código del departamento al que pertenece. |

### `struct Donacion`

Representa una donación registrada.

| Campo | Tipo | Uso |
|---|---|---|
| `codigo` | `char[15]` | Código consecutivo, por ejemplo `DON001`. |
| `fecha` | `char[11]` | Fecha en formato `AAAA-MM-DD`. |
| `tipo` | `char[2]` | `P` para persona o `E` para empresa. |
| `documento` | `char[20]` | Cédula o NIT del donante. |
| `valor` | `long long` | Valor monetario de la donación. |
| `concepto` | `char[100]` | Descripción o concepto. |

**Relación importante:** una donación no almacena una copia completa del donante. Guarda el tipo (`P` o `E`) y el documento que permite localizarlo en `personas.txt` o `empresas.txt`.

## 4. Módulo principal: `main.c`

La función `main()` es el punto inicial de ejecución:

1. Llama a `menuPrincipal()`.
2. Espera a que el usuario salga del menú.
3. Retorna `0` para indicar finalización normal.

El flujo general es:

```text
main()
  └── menuPrincipal()
        ├── menuAdministrador()
        ├── menuContador()
        └── menuPublico()
```

## 5. Funciones comunes: `funciones.c`

Este módulo concentra las herramientas que utilizan los demás módulos.

### Lectura y cancelación

| Función | Descripción |
|---|---|
| `leerLinea(mensaje, destino, tam)` | Solicita una línea de texto, controla su longitud y la copia al destino. |
| `leer(mensaje, destino, tam)` | Lee un dato y reconoce `0` como cancelación. Retorna 1 si continúa y 0 si cancela. |
| `avisoCancelar()` | Informa que se puede escribir `0` para cancelar. |
| `leerOpcion()` | Lee una opción de menú de un solo dígito; retorna -1 si no es válida. |

### Comparación y validación

| Función | Descripción |
|---|---|
| `iguales(a, b)` | Compara dos cadenas carácter por carácter. Retorna 1 si son iguales. |
| `soloNumeros(texto)` | Comprueba que la cadena no esté vacía y contenga únicamente dígitos. |
| `letraEspecial(texto, i)` | Reconoce letras acentuadas, ñ y ü en las codificaciones contempladas por el código. Retorna la cantidad de bytes que ocupa el carácter o 0. |
| `hayLetra(texto)` | Comprueba que exista al menos una letra. |
| `soloLetras(texto)` | Acepta letras, letras especiales reconocidas y espacios; exige al menos una letra. |
| `leerNumero(mensaje, destino, tam)` | Solicita un dato numérico y repite la lectura si contiene caracteres no numéricos. |
| `leerNombre(mensaje, destino, tam)` | Solicita un texto compuesto por letras y espacios. |
| `leerTexto(mensaje, destino, tam)` | Solicita texto descriptivo; permite números y signos, pero exige al menos una letra. |
| `codigoValido(codigo, prefijo, digitos)` | Comprueba un prefijo seguido por una cantidad exacta de dígitos. |
| `valorValido(texto)` | Comprueba que el valor tenga solo dígitos, sea mayor que cero y no supere 12 dígitos. |
| `leerValor(mensaje, destino, tam, valor)` | Lee un valor monetario validado y lo convierte a `long long`. |
| `fechaValida(fecha)` | Comprueba el formato `AAAA-MM-DD`, el rango del calendario y los años bisiestos. |
| `fechaNoFutura(fecha)` | Comprueba que la fecha no sea posterior al día actual. |
| `leerFecha(mensaje, destino)` | Solicita una fecha válida y no futura. |

### Menús por perfil

| Función | Responsabilidad |
|---|---|
| `menuPrincipal()` | Muestra los perfiles disponibles y permite salir del sistema. |
| `menuAdministrador()` | Accede a los módulos de personas, empresas, entidades, departamentos, municipios y donaciones. |
| `menuContador()` | Permite registrar y desglosar donaciones. |
| `menuPublico()` | Permite consultar donaciones, departamentos y municipios. |

## 6. Módulos de gestión

Los módulos de gestión siguen un patrón parecido: buscan un registro por su identificador, muestran sus datos, permiten registrar, consultar, modificar o listar y utilizan el módulo de archivos para conservar los cambios.

### Personas: `personas.c`

| Función | Descripción |
|---|---|
| `posicionPersona(v, n, cedula)` | Busca una cédula en el arreglo y retorna su posición o -1. |
| `mostrarPersona(p)` | Muestra los campos de una persona. |
| `registrarPersona(v, n)` | Solicita y valida los datos; evita cédulas repetidas y guarda la persona. |
| `consultarPersona(v, n)` | Busca una persona por cédula y muestra sus datos. |
| `modificarPersona(v, n)` | Permite modificar nombre, municipio o teléfono. |
| `listarPersonas(v, n)` | Recorre y muestra las personas cargadas. |
| `menuPersonas()` | Controla las opciones del módulo de personas. |

### Empresas: `empresas.c`

| Función | Descripción |
|---|---|
| `posicionEmpresa(v, n, nit)` | Busca una empresa por NIT y retorna su posición o -1. |
| `mostrarEmpresa(e)` | Muestra los datos de una empresa. |
| `registrarEmpresa(v, n)` | Valida y registra una empresa donante, evitando NIT repetidos. |
| `consultarEmpresa(v, n)` | Busca una empresa por NIT. |
| `modificarEmpresa(v, n)` | Permite modificar los datos editables de una empresa. |
| `listarEmpresas(v, n)` | Muestra las empresas cargadas. |
| `menuEmpresas()` | Controla las opciones del módulo de empresas. |

### Entidades beneficiarias: `entidades.c`

| Función | Descripción |
|---|---|
| `posicionEntidad(v, n, nit)` | Busca una entidad por NIT. |
| `mostrarEntidad(e)` | Muestra los datos de una entidad beneficiaria. |
| `registrarEntidad(v, n)` | Valida y registra una entidad, incluyendo municipio, tipo de ayuda y representante. |
| `consultarEntidad(v, n)` | Busca una entidad por NIT. |
| `modificarEntidad(v, n)` | Permite modificar nombre, municipio, tipo de ayuda o representante. |
| `listarEntidades(v, n)` | Muestra las entidades cargadas. |
| `menuEntidades()` | Controla las opciones del módulo de entidades. |

### Departamentos: `departamentos.c`

| Función | Descripción |
|---|---|
| `posicionDepartamento(v, n, codigo)` | Busca un departamento por código. |
| `mostrarDepartamento(d)` | Muestra código y nombre. |
| `registrarDepartamento(v, n)` | Valida el código y el nombre; evita códigos repetidos. |
| `consultarDepartamento(v, n)` | Busca un departamento por código. |
| `modificarDepartamento(v, n)` | Modifica el nombre. El código se conserva porque otros registros lo utilizan. |
| `mostrarDepartamentos()` | Carga y muestra los departamentos guardados. |
| `menuDepartamentos()` | Controla las opciones del módulo. |

### Municipios: `municipios.c`

| Función | Descripción |
|---|---|
| `posicionMunicipio(v, n, codigo)` | Busca un municipio por código. |
| `mostrarMunicipio(m)` | Muestra el municipio y busca el nombre de su departamento. |
| `leerDepartamento(destino)` | Permite seleccionar un departamento existente. |
| `registrarMunicipio(v, n)` | Valida el código, el nombre y el departamento asociado. |
| `consultarMunicipio(v, n)` | Busca un municipio por código. |
| `modificarMunicipio(v, n)` | Permite modificar nombre o departamento; conserva el código. |
| `listarMunicipios()` | Muestra los municipios y sus departamentos. |
| `menuMunicipios()` | Controla las opciones del módulo. |

### Donaciones: `donaciones.c`

| Función | Descripción |
|---|---|
| `buscarDonante(tipo, documento, nombre)` | Busca el donante en personas o empresas. Retorna 1 si existe, 0 si no existe y -1 si el archivo presenta errores. |
| `registrarDonacion()` | Genera el código consecutivo, identifica al donante, solicita fecha, valor y concepto y guarda la donación. |
| `desglosarDonaciones(publico)` | Muestra las donaciones y calcula cantidad y total recaudado. El parámetro controla qué datos del donante se muestran. |

El código de donación se genera con el prefijo `DON` y tres dígitos. Para calcular el siguiente consecutivo, el programa busca el mayor código existente y le suma uno. El rango implementado llega hasta `DON999`.

En el desglose interno (`publico == 0)) se muestran cédula/NIT y nombre o razón social. En la consulta pública (`publico != 0)) se oculta la cédula de las personas y los nombres de los donantes; el NIT de las empresas sí se muestra.

## 7. Manejo de archivos: `archivos.c`

Este módulo conecta las estructuras de C con los archivos TXT. Cada campo se guarda en una línea independiente. Los registros se leen en el mismo orden en que fueron escritos.

### Funciones de lectura y relaciones

| Función | Descripción |
|---|---|
| `leerCampo(archivo, destino, tam)` | Lee una línea, elimina los saltos de línea y verifica que el campo tenga una longitud válida. Retorna 1 si leyó, 0 si llegó al final y -1 si el campo es inválido. |
| `existeDepartamento(codigo)` | Busca un código en `departamentos.txt`. |
| `existeMunicipio(codigo)` | Busca un código en `municipios.txt`. |
| `mostrarMunicipios()` | Muestra los códigos y nombres de los municipios almacenados. |
| `leerMunicipio(destino)` | Muestra municipios y solicita un código existente. |

### Funciones de carga

Las funciones `cargar...` leen los archivos y construyen arreglos de estructuras. En general, retornan la cantidad de registros leídos; retornan -1 cuando detectan registros inválidos. Si el archivo no existe o no se puede abrir, varias funciones retornan 0.

- `cargarPersonas(v)`
- `cargarEmpresas(v)`
- `cargarEntidades(v)`
- `cargarDepartamentos(v)`
- `cargarMunicipios(v)`
- `cargarDonaciones(v)`

Durante la carga se comprueban campos, formatos, identificadores duplicados y algunas relaciones entre registros. Por ejemplo, el municipio asociado a personas, empresas y entidades debe existir; el departamento asociado a un municipio también debe existir.

### Funciones de escritura

| Función | Comportamiento |
|---|---|
| `agregarPersona(p)` | Añade una persona al final de `personas.txt`. |
| `guardarPersonas(v, n)` | Reescribe `personas.txt` con el arreglo actualizado. |
| `agregarEmpresa(e)` | Añade una empresa a `empresas.txt`. |
| `guardarEmpresas(v, n)` | Reescribe `empresas.txt`. |
| `agregarEntidad(e)` | Añade una entidad a `entidades.txt`. |
| `guardarEntidades(v, n)` | Reescribe `entidades.txt`. |
| `guardarDepartamentos(v, n)` | Reescribe `departamentos.txt`. |
| `guardarMunicipios(v, n)` | Reescribe `municipios.txt`. |
| `agregarDonacion(d)` | Añade una donación a `donaciones.txt`. |

Las funciones auxiliares `repetidoPersona`, `repetidoEmpresa`, `repetidoEntidad`, `repetidoDepartamento`, `repetidoMunicipio` y `repetidoDonacion` son privadas de `archivos.c` (`static`). Se utilizan para detectar identificadores duplicados durante la carga de los archivos.

## 8. Formato de los archivos TXT

Los archivos se guardan en la carpeta de ejecución. Cada campo ocupa una línea y los registros se escriben uno después de otro, sin separadores adicionales.

| Archivo | Orden de los campos |
|---|---|
| `personas.txt` | cédula, nombre, código de municipio, teléfono |
| `empresas.txt` | NIT, razón social, sector, código de municipio |
| `entidades.txt` | NIT, nombre, código de municipio, tipo de ayuda, representante |
| `departamentos.txt` | código, nombre |
| `municipios.txt` | código, nombre, código de departamento |
| `donaciones.txt` | código, fecha, tipo de donante, documento del donante, valor, concepto |

Ejemplo ilustrativo de una persona en `personas.txt`:

```text
123456789
Ana María Pérez
66001
3001234567
```

**Importante:** no cambies el orden de los campos ni agregues líneas vacías entre ellos. Si se modifica el formato manualmente, la carga puede detectar el archivo como inválido.

## 9. Validaciones implementadas en v7

- Los campos numéricos de identificación y contacto se validan para aceptar dígitos.
- Los nombres de personas, departamentos y municipios aceptan letras y espacios, incluidas las letras especiales reconocidas por `letraEspecial()`.
- Los textos descriptivos pueden incluir números y signos, pero deben contener al menos una letra.
- Los identificadores se comprueban para evitar duplicados.
- Los códigos de donación tienen el formato `DON` + tres dígitos.
- Los valores de donación deben ser mayores que cero y tener máximo 12 dígitos.
- Las fechas deben existir en el calendario, utilizar `AAAA-MM-DD`, ser del año 1900 en adelante y no ser futuras.
- El donante debe existir antes de registrar una donación y debe corresponder al tipo seleccionado.
- Se comprueban relaciones geográficas al cargar registros: municipios asociados a personas, empresas y entidades; y departamentos asociados a municipios.
- La capacidad máxima de cada arreglo es `MAX` (100).

La validación exacta de longitud o formato de los códigos de departamento y municipio no está restringida a una longitud específica en el código actual: se verifica que sean numéricos y que no se repitan.

## 10. Perfiles y opciones disponibles

| Perfil | Opciones del código actual |
|---|---|
| Administrador | Gestionar personas, empresas donantes, entidades beneficiarias, departamentos y municipios; registrar y desglosar donaciones. |
| Contador | Registrar y desglosar donaciones. |
| Consulta pública | Desglosar donaciones, mostrar departamentos y listar municipios. |

Los perfiles son menús de acceso por selección. En esta versión **no hay un inicio de sesión con usuario y contraseña implementado**.

## 11. Compilar y ejecutar

### Windows con MSYS2 UCRT64

El proyecto puede compilarse con GCC desde la carpeta que contiene los archivos fuente:

```bat
D:\msys64\ucrt64\bin\gcc.exe -Wall -Wextra -std=c11 main.c funciones.c archivos.c personas.c empresas.c entidades.c departamentos.c municipios.c donaciones.c -o main.exe
```

Luego se ejecuta:

```bat
main.exe
```

Si se utiliza `ejecutar.bat`, revisa que la variable `MINGW_BIN` apunte a la carpeta donde está `gcc.exe`. Ejecuta el programa desde la carpeta del proyecto para que encuentre los archivos TXT.

El programa utiliza comandos de consola de Windows como `cls`, `pause` y `color`; por ello, la experiencia prevista es en Windows.

## 12. Estado funcional de esta versión

### Implementado en el código

- Gestión de personas, empresas y entidades beneficiarias.
- Gestión de departamentos y municipios.
- Registro de donaciones con código consecutivo.
- Consulta y desglose de donaciones con total acumulado.
- Persistencia de registros mediante archivos TXT.
- Validaciones de entrada y comprobaciones durante la carga de archivos.
- Menús separados para administrador, contador y consulta pública.

### Aún no implementado en esta versión

- Inicio de sesión real con usuarios y contraseñas.
- Módulo de entregas de recursos.
- Control de saldo de donaciones y egresos.
- Informes y estadísticas adicionales.

Esta sección describe el código disponible en la rama `v7`; no representa funcionalidades futuras como si ya estuvieran desarrolladas.

---

## 13. Recomendaciones para mantener el proyecto

1. Si agregas un campo a una estructura, actualiza también la lectura y escritura del archivo correspondiente.
2. Si cambias el orden de los campos de un TXT, actualiza las funciones `cargar...`, `agregar...` y `guardar...`.
3. Declara en el archivo `.h` las funciones que deban ser utilizadas desde otros módulos.
4. Mantén las validaciones comunes en `funciones.c` para evitar duplicar código.
5. Al agregar una nueva entidad del sistema, define su estructura, su archivo TXT y las funciones de carga y persistencia.
6. Después de modificar el código, compila todos los módulos juntos y prueba registro, consulta, modificación, cancelación y lectura de archivos.

**Nota de alcance:** esta guía se elaboró a partir de los archivos fuente de la rama `v7`. La documentación describe las funciones encontradas en el código; no afirma que los módulos pendientes estén implementados ni que se haya ejecutado una prueba de compilación durante la elaboración de esta guía.


---

## 14. Catálogo exhaustivo de funciones del código fuente

Este apartado enumera **todas las funciones definidas en los archivos fuente `.c` de esta rama**, incluidas las funciones auxiliares declaradas como `static`. Se incluyen también sus parámetros para que se puedan localizar directamente en el código. Las funciones de la biblioteca estándar de C (`printf`, `fopen`, `strlen`, etc.) se explican por separado en la sección 15.

### 14.1 `main.c`

| Función y parámetros | Descripción |
|---|---|
| `int main()` | Punto de entrada del programa. Llama a `menuPrincipal()` y retorna 0 al terminar. |

### 14.2 `funciones.c`

| Función y parámetros | Descripción |
|---|---|
| `void leerLinea(char mensaje[], char destino[], int tam)` | Lee una línea, comprueba que quepa en el arreglo destino y gestiona el fin de entrada. |
| `int leer(char mensaje[], char destino[], int tam)` | Utiliza `leerLinea`; si el usuario escribe `0`, cancela y retorna 0. Si acepta el dato, lo copia y retorna 1. |
| `void avisoCancelar()` | Imprime la indicación para cancelar escribiendo 0. |
| `int iguales(char a[], char b[])` | Compara dos cadenas y retorna 1 cuando son iguales, o 0 cuando son diferentes. |
| `int soloNumeros(char texto[])` | Retorna 1 si la cadena no está vacía y todos sus caracteres son dígitos. |
| `int letraEspecial(char texto[], int i)` | Reconoce en la posición indicada letras acentuadas, ñ y ü en las codificaciones contempladas. Retorna 1 o 2 según los bytes ocupados; 0 si no reconoce una letra especial. |
| `int hayLetra(char texto[])` | Retorna 1 si encuentra al menos una letra, incluyendo las letras especiales reconocidas. |
| `int soloLetras(char texto[])` | Retorna 1 si el texto contiene únicamente letras reconocidas y espacios, y al menos una letra. |
| `int leerOpcion()` | Lee una opción de menú de un solo dígito. Retorna -1 si la entrada no cumple ese formato. |
| `int leerNumero(char mensaje[], char destino[], int tam)` | Solicita un dato numérico. Repite la lectura hasta recibir dígitos o una cancelación. |
| `int leerNombre(char mensaje[], char destino[], int tam)` | Solicita un nombre formado por letras reconocidas y espacios. |
| `int leerTexto(char mensaje[], char destino[], int tam)` | Solicita un texto descriptivo que debe contener al menos una letra; admite números y signos. |
| `int valorValido(char texto[])` | Comprueba que el valor contenga dígitos, sea mayor que cero y tenga máximo 12 dígitos. |
| `int leerValor(char mensaje[], char destino[], int tam, long long *valor)` | Solicita un valor monetario, lo valida y lo convierte a `long long` mediante el puntero recibido. |
| `int codigoValido(char codigo[], char prefijo[], int digitos)` | Verifica que el código tenga el prefijo indicado y la cantidad exacta de dígitos. |
| `int fechaValida(char fecha[])` | Comprueba el formato AAAA-MM-DD y la existencia de la fecha, incluidos los años bisiestos. |
| `int fechaNoFutura(char fecha[])` | Compara la fecha recibida con la fecha actual y retorna 1 si no es futura. |
| `int leerFecha(char mensaje[], char destino[])` | Solicita una fecha válida y no posterior al día actual. |
| `void menuAdministrador()` | Presenta las opciones de gestión del administrador y dirige a los módulos correspondientes. |
| `void menuContador()` | Presenta las opciones de registro y desglose de donaciones para el contador. |
| `void menuPublico()` | Presenta las opciones de consulta pública de donaciones, departamentos y municipios. |
| `void menuPrincipal()` | Presenta los perfiles disponibles y controla el ciclo del menú inicial. |

### 14.3 `archivos.c`

Las seis funciones que comienzan por `repetido` son auxiliares privadas: tienen el modificador `static`, por lo que solo se pueden utilizar dentro de `archivos.c`.

| Función y parámetros | Descripción |
|---|---|
| `static int repetidoPersona(struct Persona v[], int n, char k[])` | Recorre las personas cargadas y comprueba si la cédula `k` ya aparece. |
| `static int repetidoEmpresa(struct Empresa v[], int n, char k[])` | Comprueba si el NIT `k` ya aparece entre las empresas cargadas. |
| `static int repetidoEntidad(struct Entidad v[], int n, char k[])` | Comprueba si el NIT `k` ya aparece entre las entidades cargadas. |
| `static int repetidoDepartamento(struct Departamento v[], int n, char k[])` | Comprueba si el código `k` ya aparece entre los departamentos cargados. |
| `static int repetidoMunicipio(struct Municipio v[], int n, char k[])` | Comprueba si el código `k` ya aparece entre los municipios cargados. |
| `static int repetidoDonacion(struct Donacion v[], int n, char k[])` | Comprueba si el código `k` ya aparece entre las donaciones cargadas. |
| `int leerCampo(FILE *archivo, char destino[], int tam)` | Lee una línea del archivo, elimina CR/LF y comprueba que el campo no esté vacío ni exceda el tamaño permitido. Retorna 1 si lee, 0 al finalizar y -1 si el campo es inválido. |
| `int existeDepartamento(char codigo[])` | Busca el código en `departamentos.txt` y retorna si lo encuentra. |
| `int existeMunicipio(char codigo[])` | Busca el código en `municipios.txt`; retorna -1 si no puede abrir el archivo. |
| `void mostrarMunicipios()` | Lee y muestra el código y nombre de cada municipio disponible. |
| `int leerMunicipio(char destino[])` | Muestra los municipios y solicita un código existente; permite cancelar. |
| `int cargarPersonas(struct Persona v[])` | Carga personas en el arreglo, valida campos, municipio y cédulas repetidas. Retorna cantidad o -1 si detecta datos inválidos. |
| `void agregarPersona(struct Persona p)` | Añade los campos de una persona al final de `personas.txt`. |
| `void guardarPersonas(struct Persona v[], int n)` | Sobrescribe `personas.txt` con los primeros `n` elementos del arreglo. |
| `int cargarEntidades(struct Entidad v[])` | Carga entidades, valida sus campos, municipio y NIT repetidos. |
| `void agregarEntidad(struct Entidad e)` | Añade una entidad al final de `entidades.txt`. |
| `void guardarEntidades(struct Entidad v[], int n)` | Sobrescribe `entidades.txt` con las entidades del arreglo. |
| `int cargarDepartamentos(struct Departamento v[])` | Carga departamentos y comprueba código, nombre y códigos duplicados. |
| `void guardarDepartamentos(struct Departamento v[], int n)` | Sobrescribe `departamentos.txt` con los departamentos del arreglo. |
| `int cargarMunicipios(struct Municipio v[])` | Carga municipios y comprueba código, nombre, departamento existente y códigos duplicados. |
| `void guardarMunicipios(struct Municipio v[], int n)` | Sobrescribe `municipios.txt` con los municipios del arreglo. |
| `int cargarEmpresas(struct Empresa v[])` | Carga empresas y comprueba NIT, razón social, sector, municipio y NIT duplicados. |
| `void agregarEmpresa(struct Empresa e)` | Añade una empresa al final de `empresas.txt`. |
| `void guardarEmpresas(struct Empresa v[], int n)` | Sobrescribe `empresas.txt` con las empresas del arreglo. |
| `int cargarDonaciones(struct Donacion v[])` | Carga donaciones y valida código, fecha, tipo, documento, valor, concepto y códigos repetidos. |
| `void agregarDonacion(struct Donacion d)` | Añade una donación al final de `donaciones.txt`. |

### 14.4 `personas.c`

| Función y parámetros | Descripción |
|---|---|
| `int posicionPersona(struct Persona v[], int n, char cedula[])` | Busca una cédula en el arreglo y retorna su índice; retorna -1 si no la encuentra. |
| `void mostrarPersona(struct Persona p)` | Imprime cédula, nombre, municipio y teléfono. |
| `void registrarPersona(struct Persona v[], int n)` | Solicita los datos, valida cédula única, nombre, municipio y teléfono y guarda el registro. |
| `void consultarPersona(struct Persona v[], int n)` | Solicita una cédula, busca la persona y muestra sus datos si existe. |
| `void modificarPersona(struct Persona v[], int n)` | Busca por cédula y permite modificar nombre, municipio o teléfono. |
| `void listarPersonas(struct Persona v[], int n)` | Recorre el arreglo y muestra todas las personas cargadas. |
| `void menuPersonas()` | Carga los registros y controla las opciones del módulo de personas. |

### 14.5 `empresas.c`

| Función y parámetros | Descripción |
|---|---|
| `int posicionEmpresa(struct Empresa v[], int n, char nit[])` | Busca una empresa por NIT y retorna su índice; -1 si no existe. |
| `void mostrarEmpresa(struct Empresa e)` | Imprime NIT, razón social, sector y municipio. |
| `void registrarEmpresa(struct Empresa v[], int n)` | Solicita y valida los datos de una empresa donante y evita NIT duplicados. |
| `void consultarEmpresa(struct Empresa v[], int n)` | Busca una empresa por NIT y muestra su información. |
| `void modificarEmpresa(struct Empresa v[], int n)` | Busca por NIT y permite modificar los campos editables de la empresa. |
| `void listarEmpresas(struct Empresa v[], int n)` | Recorre y muestra las empresas cargadas. |
| `void menuEmpresas()` | Carga las empresas y controla las opciones del módulo. |

### 14.6 `entidades.c`

| Función y parámetros | Descripción |
|---|---|
| `int posicionEntidad(struct Entidad v[], int n, char nit[])` | Busca una entidad por NIT y retorna su índice; -1 si no existe. |
| `void mostrarEntidad(struct Entidad e)` | Imprime NIT, nombre, municipio, tipo de ayuda y representante. |
| `void registrarEntidad(struct Entidad v[], int n)` | Solicita y valida los datos de una entidad beneficiaria; evita NIT duplicados. |
| `void consultarEntidad(struct Entidad v[], int n)` | Busca una entidad por NIT y muestra su información. |
| `void modificarEntidad(struct Entidad v[], int n)` | Permite modificar nombre, municipio, tipo de ayuda o representante. |
| `void listarEntidades(struct Entidad v[], int n)` | Recorre y muestra las entidades cargadas. |
| `void menuEntidades()` | Carga las entidades y controla las opciones del módulo. |

### 14.7 `departamentos.c`

| Función y parámetros | Descripción |
|---|---|
| `int posicionDepartamento(struct Departamento v[], int n, char codigo[])` | Busca un departamento por código y retorna su índice; -1 si no existe. |
| `void mostrarDepartamento(struct Departamento d)` | Imprime el código y nombre del departamento. |
| `void registrarDepartamento(struct Departamento v[], int n)` | Solicita código y nombre, evita códigos repetidos y guarda el nuevo departamento. |
| `void consultarDepartamento(struct Departamento v[], int n)` | Busca un departamento por código y muestra sus datos. |
| `void modificarDepartamento(struct Departamento v[], int n)` | Modifica el nombre del departamento; conserva el código utilizado por los municipios. |
| `void mostrarDepartamentos()` | Carga y muestra todos los departamentos registrados. |
| `void menuDepartamentos()` | Carga los departamentos y controla las opciones del módulo. |

### 14.8 `municipios.c`

| Función y parámetros | Descripción |
|---|---|
| `int posicionMunicipio(struct Municipio v[], int n, char codigo[])` | Busca un municipio por código y retorna su índice; -1 si no existe. |
| `void mostrarMunicipio(struct Municipio m)` | Muestra código y nombre del municipio y consulta el nombre del departamento asociado. |
| `int leerDepartamento(char destino[])` | Carga y muestra departamentos; solicita un código existente y permite cancelar. |
| `void registrarMunicipio(struct Municipio v[], int n)` | Solicita código, nombre y departamento; evita códigos duplicados y guarda el registro. |
| `void consultarMunicipio(struct Municipio v[], int n)` | Busca un municipio por código y muestra sus datos. |
| `void modificarMunicipio(struct Municipio v[], int n)` | Permite modificar nombre o departamento; conserva el código del municipio. |
| `void listarMunicipios()` | Carga y muestra los municipios con la información del departamento. |
| `void menuMunicipios()` | Carga los municipios y controla las opciones del módulo. |

### 14.9 `donaciones.c`

| Función y parámetros | Descripción |
|---|---|
| `int buscarDonante(char tipo[], char documento[], char nombre[])` | Busca en personas si el tipo es P o en empresas en caso contrario. Copia el nombre encontrado. Retorna 1 si existe, 0 si no existe y -1 si el archivo presenta errores. |
| `void registrarDonacion()` | Carga donaciones, calcula el siguiente código DON, solicita tipo y documento del donante, verifica su existencia, solicita fecha, valor y concepto y guarda la donación. |
| `void desglosarDonaciones(int publico)` | Recorre las donaciones, muestra los campos permitidos según el perfil y calcula cantidad y valor total. |

### 14.10 Comprobación de cobertura

El inventario anterior incluye las funciones encontradas en los nueve archivos fuente de esta rama:

| Archivo fuente | Funciones definidas |
|---|---:|
| `main.c` | 1 |
| `funciones.c` | 22 |
| `archivos.c` | 26 |
| `personas.c` | 7 |
| `empresas.c` | 7 |
| `entidades.c` | 7 |
| `departamentos.c` | 7 |
| `municipios.c` | 8 |
| `donaciones.c` | 3 |
| **Total** | **88** |

El total incluye las seis funciones auxiliares `static` de `archivos.c`. No se cuentan como funciones las declaraciones de prototipos de los archivos `.h`, porque corresponden a las mismas implementaciones.

## 15. Funciones de biblioteca estándar utilizadas

Además de las funciones propias del proyecto, el código utiliza funciones de las bibliotecas estándar de C. No son funciones creadas por el proyecto, pero es importante conocerlas para entender la implementación.

### Entrada y salida: `stdio.h`

| Función | Uso en el proyecto |
|---|---|
| `printf()` | Muestra mensajes, menús y resultados en consola. |
| `scanf()` | Lee la entrada del usuario. |
| `getchar()` | Lee un carácter de la entrada estándar. |
| `fopen()` | Abre un archivo en modo lectura, escritura o anexado. |
| `fclose()` | Cierra un archivo abierto. |
| `fgets()` | Lee una línea o una cantidad limitada de caracteres desde un archivo. |
| `fprintf()` | Escribe campos formateados en un archivo. |
| `snprintf()` | Construye una cadena con formato y limita la cantidad de caracteres escritos. |

### Cadenas: `string.h`

| Función | Uso en el proyecto |
|---|---|
| `strlen()` | Calcula la longitud de una cadena. |
| `strcpy()` | Copia una cadena en otra. |
| `strcmp()` | Compara cadenas; se utiliza, por ejemplo, para reconocer la opción de cancelación. |
| `strncmp()` | Compara una cantidad específica de caracteres, como el prefijo de un código. |

### Conversión numérica: `stdlib.h`

| Función | Uso en el proyecto |
|---|---|
| `atoi()` | Convierte una cadena numérica a `int`, por ejemplo para interpretar partes de una fecha o código. |
| `atoll()` | Convierte la cadena del valor de una donación a `long long`. |
| `system()` | Ejecuta comandos del sistema, como `cls`, `pause` y `color` en Windows. |

### Fecha y hora: `time.h`

| Función | Uso en el proyecto |
|---|---|
| `time()` | Obtiene el tiempo actual del sistema. |
| `localtime()` | Convierte el tiempo actual a la fecha y hora local. |
| `strftime()` | Da formato a la fecha actual como `AAAA-MM-DD`. |

### Macros y recursos del lenguaje

| Elemento | Uso |
|---|---|
| `NULL` | Comprueba si una operación de archivo o conversión devolvió un puntero nulo. |
| `EOF` | Identifica el fin de un flujo de entrada. |
| `FILE` | Tipo utilizado para manejar archivos. |
| `static` | Limita la visibilidad de las funciones auxiliares `repetido...` al archivo `archivos.c`. |
| `#include` | Incorpora declaraciones de bibliotecas y encabezados del proyecto. |
| `#define` | Define constantes simbólicas, como `MAX` y `MAX_DIGITOS_VALOR`. |
| `#ifndef`, `#define`, `#endif` | Evitan inclusiones múltiples de los encabezados. |

**Alcance de este catálogo:** se enumeran todas las funciones definidas por el proyecto en los archivos `.c` de la rama `v7`, junto con las funciones estándar identificadas en el código revisado. Si se agrega, elimina o cambia una función en el código, este apartado debe actualizarse para conservar la correspondencia entre implementación y documentación.

---

# Cambios de la rama v8

La rama v8 parte de v7 e incorpora los requisitos P4 y P6 de la lista de validaciones.

## P4. Inicio de sesión y clave enmascarada

Al iniciar el programa se solicita usuario y clave. La clave se captura carácter por carácter y en pantalla se muestra un asterisco (*) por cada carácter escrito. Se admite Retroceso para corregir la clave.

Se permiten tres intentos por sesión. Los perfiles y credenciales iniciales de esta versión son:

| Perfil | Usuario | Clave |
|---|---|---|
| Administrador | admin | admin123 |
| Contador | contador | cont123 |
| Consulta pública | consulta | consulta123 |

Importante: estas credenciales están definidas directamente en funciones.c. Es un inicio de sesión básico para el alcance académico; no es un sistema de administración de usuarios ni almacena contraseñas cifradas. La lectura enmascarada usa getch() de conio.h, por lo que está orientada a la consola de Windows/MSYS2.

Funciones nuevas:
- leerClave(char clave[], int tam): captura la clave, muestra * y permite borrar caracteres con Retroceso.
- iniciarSesion(): valida las credenciales y devuelve el perfil autorizado.

## P6. Porcentaje de apoyos por departamento

La estadística se calcula según el municipio de la entidad beneficiaria, no según la ubicación del donante.

Al registrar una donación, el sistema solicita seleccionar una entidad beneficiaria existente mediante su NIT. El municipio de esa entidad permite identificar el departamento al que se atribuye el apoyo.

El informe:
1. Recorre las donaciones registradas.
2. Busca la entidad beneficiaria relacionada con cada donación.
3. Obtiene el municipio de la entidad y el departamento de ese municipio.
4. Suma los valores de las donaciones por departamento.
5. Calcula el porcentaje de cada departamento sobre el total de apoyos asignados.
6. Muestra una barra de caracteres # proporcional al porcentaje.

Fórmula utilizada:

Porcentaje = (valor asignado al departamento / total de valores asignados) * 100

La opción está disponible en el menú de administrador y en consulta pública.

### Persistencia de la relación donación-entidad

Para conservar compatibilidad con el formato anterior de donaciones.txt, la relación se almacena en un archivo separado llamado donaciones_entidades.txt. Cada relación ocupa dos líneas:

1. Código de donación (DON001, por ejemplo).
2. NIT de la entidad beneficiaria.

Las donaciones que ya existían antes de v8 no tienen una relación automática con una entidad. Por eso no se incluyen en los porcentajes hasta que exista su relación correspondiente. Las nuevas donaciones sí guardan esa asociación al registrarse.

## Archivos y funciones modificados en v8

- estructuras.h: agrega nitEntidad a struct Donacion.
- funciones.c y funciones.h: agregan el inicio de sesión y la captura enmascarada de claves; incorporan la opción de estadísticas a los menús.
- donaciones.c y donaciones.h: solicitan la entidad beneficiaria y calculan porcentajes por departamento mediante barras.
- archivos.c y archivos.h: guardan la relación entre el código de donación y el NIT de la entidad beneficiaria.

Los requisitos P1, P2, P3 y P5 se conservan de v7: validación numérica de cédulas, nombres sin números, fechas válidas y valores de donación positivos.
