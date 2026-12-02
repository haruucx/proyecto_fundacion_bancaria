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
