<div align="center">

# 🤝 Fundación Colombia Solidaria

**Sistema de gestión de donaciones y ayudas humanitarias**

![Lenguaje](https://img.shields.io/badge/C-C11-00599C?logo=c&logoColor=white)
![Aplicación](https://img.shields.io/badge/App-Consola-333333)
![Datos](https://img.shields.io/badge/Datos-Archivos%20.txt-2E7D32)

Proyecto estudiantil · Programación II

[Inicio rápido](#-inicio-rápido) · [Uso](#-uso) · [Datos](#-datos) · [Estado](#-estado)

</div>

---

## 🚀 Inicio rápido

**Windows:** haz doble clic en `ejecutar.bat`. Compila y abre el programa.

> [!NOTE]
> El script busca GCC en `D:\msys64\ucrt64\bin`. Si lo tienes en otra ruta, cambia `MINGW_BIN` dentro de `ejecutar.bat`.

<details>
<summary><b>Compilar manualmente</b></summary>

```bash
gcc -Wall -Wextra -std=c11 main.c funciones.c archivos.c personas.c empresas.c entidades.c departamentos.c municipios.c donaciones.c -o main
```

Ejecuta el programa desde la carpeta del proyecto para que encuentre los `.txt`. Está pensado para Windows: usa `cls`, `pause` y `color`.

</details>

## 🧭 Uso

| Perfil | Puede |
|---|---|
| 🛠️ **Administrador** | Gestionar personas, empresas donantes, entidades, departamentos y municipios; registrar y ver donaciones |
| 📒 **Contador** | Registrar y ver donaciones |
| 👀 **Consulta pública** | Ver donaciones (sin cédulas), departamentos y municipios |

### ⌨️ Mientras escribes

| Quiero... | Hago |
|---|---|
| Corregir lo que estoy escribiendo | **Retroceso**, antes de presionar Enter |
| Cancelar un registro, consulta o cambio | Escribo **`0`** y presiono **Enter** |
| Corregir un dato que ya envié | Cancelo con `0` y empiezo de nuevo |

> [!IMPORTANT]
> Al cancelar no se guarda nada. Por eso `0` no se puede usar como dato (por ejemplo, como código).

### 💰 Registrar una donación

```mermaid
flowchart LR
    A[Departamento] --> B[Municipio] --> C[Persona o empresa donante] --> D[Donación]
```

Si el departamento y el municipio ya existen, solo registra el donante y luego la donación.

> [!TIP]
> **Empresas donantes** dan dinero. **Entidades beneficiarias** lo reciben. Se registran por separado.

## 🗂️ Datos

Cada dato va en **una línea**, en este orden y sin líneas vacías:

| Archivo | Campos |
|---|---|
| `personas.txt` | cédula · nombre · municipio · teléfono |
| `empresas.txt` | NIT · razón social · sector · municipio |
| `entidades.txt` | NIT · nombre · municipio · tipo de ayuda · representante |
| `departamentos.txt` | código · nombre |
| `municipios.txt` | código · nombre · código del departamento |
| `donaciones.txt` | código · fecha · tipo (`P`/`E`) · documento · valor · concepto |

`donaciones.txt` se crea con la primera donación.

<details>
<summary><b>📁 Estructura del código</b></summary>

| Módulo | Función |
|---|---|
| `main.c` | Inicio del programa |
| `funciones` | Menús, lectura de datos y validaciones |
| `archivos` | Lectura y escritura de los `.txt` |
| `personas` · `empresas` · `entidades` | Gestión de cada registro |
| `departamentos` · `municipios` | Gestión de ubicaciones |
| `donaciones` | Registro y desglose de donaciones |
| `estructuras.h` | Estructuras de datos |

</details>

<details>
<summary><b>✅ Validaciones (versión 7)</b></summary>

- Cédulas, NIT, teléfonos y códigos de departamento/municipio: solo números.
- Nombres de personas, representantes, departamentos y municipios: solo letras y espacios. Se aceptan únicamente á é í ó ú ü ñ (mayúsculas y minúsculas); cualquier otro símbolo se rechaza.
- Sector económico y tipo de ayuda: solo letras y espacios.
- Razón social, nombre de entidad y concepto: pueden llevar números, pero deben contener letras.
- Códigos de donación: formato `DON` + 3 dígitos (ej. `DON023`). El consecutivo toma el mayor código existente + 1.
- Valores monetarios: solo dígitos, mayores que cero y de máximo 12 dígitos (sin letras, signos ni negativos).
- Fechas: formato `AAAA-MM-DD`, existentes (incluye años bisiestos), desde 1900 y no posteriores a hoy.
- Identificadores (cédula, NIT, códigos): no se permiten duplicados, ni al registrar ni al leer los `.txt`.
- Al leer los `.txt` se aplican las mismas reglas que al registrar (campos de texto, números, códigos, fechas, valores y duplicados) y se comprueban las relaciones: el municipio de personas, empresas y entidades debe existir, y el departamento de cada municipio también.
- Si se cierra la entrada de datos (fin de archivo), el programa termina ordenadamente en lugar de cortarse de golpe.
- El donante debe existir y corresponder al tipo elegido (persona → cédula, empresa → NIT).

</details>

## 📌 Estado

- [x] Personas, empresas donantes y entidades beneficiarias
- [x] Departamentos y municipios
- [x] Donaciones y total recaudado
- [x] Cancelación de operaciones
- [x] Validaciones de datos (versión 7)
- [ ] Inicio de sesión con usuario y contraseña
- [ ] Entregas de recursos
- [ ] Control de saldo, informes y estadísticas
