# Fundación Colombia Solidaria
## Sistema de gestión de donaciones y ayudas humanitarias — v11

Aplicación de consola desarrollada en C11 para registrar donantes, entidades beneficiarias, donaciones económicas y entregas de recursos. La información persiste en archivos de texto y los informes se calculan a partir de los movimientos almacenados.

## Requisitos

La rama `v11` ejecuta una compilación automática en GitHub Actions al recibir cambios.

- Windows 10/11.
- GCC de MSYS2 UCRT64.
- Compilación en C11.
- No requiere base de datos ni conexión a Internet.

## Compilar y ejecutar

La forma recomendada es ejecutar `ejecutar.bat` desde la carpeta del proyecto. También puede compilarse desde MSYS2 UCRT64:

```bash
gcc -Wall -Wextra -std=c11 main.c funciones.c archivos.c personas.c empresas.c entidades.c departamentos.c municipios.c donaciones.c entregas.c informes.c usuarios.c -o main.exe
./main.exe
```

El programa usa `windows.h` y `conio.h` para colores y captura enmascarada de claves, por lo que esta versión está orientada a Windows/MSYS2.

## Perfiles y credenciales

- **Administrador:** administra personas, empresas, entidades, departamentos, municipios, donaciones, entregas, informes y credenciales.
- **Contador:** registra donaciones y entregas; consulta movimientos, saldo e informes.
- **Consulta pública:** no requiere inicio de sesión. Puede consultar donaciones, entregas, saldo e informes sin acceder a datos personales reservados.

El archivo `usuarios.txt` almacena usuario, clave y perfil en grupos de tres líneas. Si no existe, el programa crea las credenciales iniciales:

| Usuario | Clave | Perfil |
|---|---|---|
| admin | admin123 | Administrador |
| contador | cont123 | Contador |

El administrador puede crear y eliminar cuentas desde **Administrar credenciales**. Las claves se almacenan como texto plano porque se trata de un ejercicio académico; no debe reutilizarse este mecanismo para sistemas reales.

## Módulos

| Archivo | Responsabilidad |
|---|---|
| `main.c` | Punto de entrada |
| `funciones.c/.h` | Lectura, validaciones, colores, menús y autenticación |
| `archivos.c/.h` | Persistencia y carga de personas, empresas, entidades, municipios, departamentos y donaciones |
| `personas.c/.h` | Gestión de personas donantes |
| `empresas.c/.h` | Gestión de empresas donantes |
| `entidades.c/.h` | Gestión de entidades beneficiarias |
| `departamentos.c/.h` | Gestión de departamentos |
| `municipios.c/.h` | Gestión de municipios |
| `donaciones.c/.h` | Registro, desglose y estadística de donaciones |
| `entregas.c/.h` | Registro de entregas, consulta y control del saldo |
| `informes.c/.h` | Informes, rankings, agrupaciones territoriales e histogramas |
| `usuarios.c/.h` | Autenticación y administración de credenciales |
| `estructuras.h` | Estructuras compartidas |

## Archivos de datos

Los registros se almacenan en archivos `.txt` en la misma carpeta del ejecutable. Los archivos de entidades y movimientos usan campos por línea para conservar compatibilidad con los registros previos:

- `personas.txt`: cédula, nombre, código de municipio y teléfono.
- `empresas.txt`: NIT, razón social, sector y código de municipio.
- `departamentos.txt`: código y nombre.
- `municipios.txt`: código, nombre y código de departamento.
- `entidades.txt`: NIT, nombre, municipio, tipo de ayuda y representante.
- `donaciones.txt`: código, fecha, tipo de donante (P/E), documento, valor y concepto.
- `donaciones_entidades.txt`: código de donación y NIT de entidad beneficiaria.
- `entregas.txt`: código, fecha, NIT de entidad, valor y concepto/recurso.
- `usuarios.txt`: usuario, clave y perfil (1 administrador, 2 contador).

No elimine los archivos de datos mientras el programa esté en uso. Se recomienda hacer copias de seguridad antes de editar los registros manualmente.

## Control financiero

- **Ingresos:** suma de los valores de `donaciones.txt`.
- **Egresos:** suma de los valores de `entregas.txt`.
- **Saldo:** ingresos menos egresos.
- Una entrega solo se registra si la entidad existe, la fecha es válida y el valor no supera el saldo disponible.
- Las entregas conservan su código ENT consecutivo y su historial no se sobrescribe al registrar nuevos movimientos.

El registro de donación guarda también la relación con la entidad beneficiaria. Si no se pueden abrir ambos archivos, no comienza la escritura de ninguno de los dos.

## Informes incluidos

1. Ingresos, egresos y saldo disponible.
2. Total donado por persona y empresa; identifica empresas sin donaciones.
3. Total de recursos recibidos por entidad.
4. Ranking de empresas por valor donado.
5. Ranking de entidades por valor recibido.
6. Recursos entregados por municipio y departamento.
7. Histograma de recursos entregados por departamento.
8. Porcentaje de donaciones asociadas a entidades por departamento.

La consulta pública no muestra cédulas ni nombres de personas donantes. El total de sus aportes se presenta agregado. Los NIT de empresas se mantienen visibles para la transparencia de las donaciones empresariales.

## Algoritmos y conceptos de Programación II

- **Búsqueda secuencial:** se utiliza para localizar identificadores y relaciones en arreglos. Complejidad temporal O(n) por búsqueda.
- **Ordenamiento de rankings:** `qsort` ordena los resúmenes de mayor a menor valor. Su complejidad promedio es O(n log n).
- **Arreglos de estructuras:** cargan temporalmente los registros para consulta y procesamiento.
- **Memoria dinámica:** los rankings reservan memoria con `calloc` y la liberan con `free`.
- **Punteros:** las funciones de lectura de valores reciben un puntero a `long long` para devolver el valor convertido.
- **Archivos:** `fopen`, `fgets`, `fprintf` y `fclose` permiten persistir y recuperar los registros.

## Datos de prueba

Los archivos incluidos en esta rama contienen registros de prueba para superar los mínimos indicados en la guía: al menos 4 departamentos, 8 municipios, 10 personas, 8 empresas, 8 entidades, 20 donaciones y 12 entregas. Incluyen empresas sin donaciones, donantes con aportes repetidos y entidades con múltiples entregas.

Los registros de prueba son ficticios y se identifican con nombres como “Persona Prueba” y “Entidad Prueba”. No representan beneficiarios reales.

## Validaciones principales

- Campos obligatorios no vacíos.
- Identificadores numéricos y códigos con formato.
- Evita duplicados al registrar entidades maestras.
- Fechas con formato AAAA-MM-DD, calendario válido y no futuras.
- Valores positivos y dentro del límite de 12 dígitos.
- Verificación de existencia de donantes, entidades y relaciones geográficas al registrar y al cargar movimientos.
- Validación de correspondencia uno a uno entre cada donación y su entidad beneficiaria.
- Reemplazo protegido de archivos maestros mediante archivo temporal y respaldo antes de sustituir el original.
- Detección de archivos territoriales ausentes o incompletos, sin confundir errores de lectura con códigos inexistentes.
- Control del saldo para impedir egresos superiores a los ingresos.
- Manejo de errores de lectura y apertura de archivos.

## Alcance y observaciones

Los informes territoriales de movimientos históricos utilizan la ubicación registrada de la entidad beneficiaria. Para conservar su trazabilidad, el sistema impide cambiar el municipio de una entidad que ya tenga entregas y también impide cambiar el departamento de un municipio donde existan entidades con entregas registradas. La compilación automática verifica que los módulos compilen, pero las pruebas interactivas deben confirmarse en el entorno Windows/MSYS2 antes de presentar el proyecto. Las claves se guardan en texto plano y el almacenamiento utiliza archivos de texto, según el alcance académico de la guía.

## Codigo a Resaltar

En esta sección se presentan tres fragmentos importantes del código fuente. Cada uno muestra una parte fundamental del funcionamiento del sistema: localizar donantes, calcular los recursos disponibles y consultar el detalle de las donaciones.

### Ejemplo 1. Búsqueda de un donante

**Archivo:** `donaciones.c`  
**Función:** `buscarDonante()`

```c
int buscarDonante(char tipo[], char documento[], char nombre[]) {
    struct Persona p[MAX];
    struct Empresa e[MAX];
    int i, n;

    if (iguales(tipo, "P")) {
        n = cargarPersonas(p);
        for (i = 0; i < n; i++) {
            if (iguales(p[i].cedula, documento)) {
                strcpy(nombre, p[i].nombre);
                return 1;
            }
        }
    } else {
        n = cargarEmpresas(e);
        for (i = 0; i < n; i++) {
            if (iguales(e[i].nit, documento)) {
                strcpy(nombre, e[i].razonSocial);
                return 1;
            }
        }
    }

    if (n == -1) return -1;
    return 0;
}
```

**Explicación:** Esta función permite comprobar si una persona o empresa está registrada antes de asociarla con una donación. Primero identifica el tipo de donante. Si es una persona, carga las personas y compara la cédula; si es una empresa, carga las empresas y compara el NIT. Cuando encuentra una coincidencia, copia el nombre correspondiente y retorna `1`. Si no lo encuentra, retorna `0`; si ocurre un error al cargar los registros, retorna `-1`.

**¿Qué se resalta?** La búsqueda secuencial, el uso de arreglos de estructuras y la validación de información antes de registrar una operación.

### Ejemplo 2. Cálculo del saldo disponible

**Archivo:** `entregas.c`  
**Funciones:** `totalDonaciones()`, `totalEntregas()` y `saldoDisponible()`

```c
long long totalDonaciones(void) {
    struct Donacion d[MAX];
    int i, n = cargarDonaciones(d);
    long long t = 0;

    if (n < 0) return -1;

    for (i = 0; i < n; i++)
        t += d[i].valor;

    return t;
}

long long totalEntregas(void) {
    struct Entrega e[MAX];
    int i, n = cargarEntregas(e);
    long long t = 0;

    if (n < 0) return -1;

    for (i = 0; i < n; i++)
        t += e[i].valor;

    return t;
}

long long saldoDisponible(void) {
    long long i = totalDonaciones();
    long long e = totalEntregas();

    if (i < 0 || e < 0 || e > i) return -1;

    return i - e;
}
```

**Explicación:** El sistema calcula primero el total de dinero recibido mediante las donaciones y después suma el valor de los recursos entregados. Finalmente, resta los egresos a los ingresos para obtener el saldo disponible. Si alguno de los archivos presenta errores o las entregas superan las donaciones, la función retorna `-1` para indicar que no puede entregar un saldo válido.

**¿Qué se resalta?** El uso de funciones para dividir un proceso en tareas pequeñas, el recorrido de arreglos de estructuras y el tipo `long long` para manejar cantidades de dinero.

### Ejemplo 3. Desglose de donaciones

**Archivo:** `donaciones.c`  
**Función:** `desglosarDonaciones()`

```c
void desglosarDonaciones(int publico) {
    tituloSeccion("DESGLOSE DE DONACIONES");
    struct Donacion v[MAX];
    char nombre[60];
    long long total = 0;
    int i, n;

    n = cargarDonaciones(v);
    if (n == -1) {
        mensajeError("Error en donaciones.txt\\n");
        return;
    }
    if (n == 0) {
        mensajeAviso("No hay donaciones registradas.\\n");
        return;
    }

    for (i = 0; i < n; i++) {
        mensajeInfo("\\nCodigo: %s\\n", v[i].codigo);
        mensajeInfo("Fecha: %s\\n", v[i].fecha);

        if (iguales(v[i].tipo, "P")) {
            mensajeInfo("Tipo de donante: Persona\\n");
            if (publico == 0) mensajeInfo("Cedula: %s\\n", v[i].documento);
        } else {
            mensajeInfo("Tipo de donante: Empresa\\n");
            mensajeInfo("NIT: %s\\n", v[i].documento);
        }

        if (publico == 0) {
            if (buscarDonante(v[i].tipo, v[i].documento, nombre) != 1) {
                strcpy(nombre, "No disponible");
            }
            if (iguales(v[i].tipo, "P")) mensajeInfo("Nombre: %s\\n", nombre);
            else mensajeInfo("Razon social: %s\\n", nombre);
        }

        mensajeInfo("Valor: $%lld\\n", v[i].valor);
        mensajeInfo("Concepto: %s\\n", v[i].concepto);
        total += v[i].valor;
    }

    mensajeInfo("\\nCantidad de donaciones: %d\\n", n);
    colorTexto(10);
    printf("\\n  TOTAL DE DONACIONES: $%lld\\n", total);
    colorTexto(7);
}
```

**Explicación:** Esta función carga las donaciones registradas y recorre el arreglo para mostrar la información de cada movimiento. También acumula los valores para calcular el total donado. El parámetro `publico` controla qué información se muestra: en la consulta pública se ocultan las cédulas y los nombres de las personas donantes, mientras que los usuarios autorizados pueden consultar esos datos.

**¿Qué se resalta?** El recorrido de estructuras, la acumulación de valores, el uso de condiciones para controlar la información visible según el perfil y la reutilización de la función `buscarDonante()`.

