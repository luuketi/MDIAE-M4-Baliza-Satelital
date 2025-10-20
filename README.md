# MDIAE - M4 - Lenguajes y sistemas operativos de aplicación espacial.

## Trabajo Práctico: Baliza Satelital

### Dependencias
* gcc
* make
* clang-format
* gcovr

### Compilación

El binario se genera dentro del directorio ```build``` con el nombre ```main```.

```bash
make main
```

### Ejecución

El ejecutable recibe tres argumentos:
* El nombre del archivo binario con la telemetría.
* El nombre del archivo CSV donde se van a escribir los valores de ingeniería de los sensores solares X, Y y Z.
* Un parámetro opcional si se quieren omitir los paquetes duplicados (requiere ordenar el archivo binario) o si no se quieren ordenar los paquetes.

```bash
./build/main TITAraw_tlmy.bin output.csv [--remove-duplicates | --no-sort]
```

### Ejecución de unit tests

```bash
make tests
```

### Generación de resultados de test coverage

Se genera dentro del directorio ```coverage``` un archivo con el nombre ```coverage.html```.

```bash
make coverage
```

### Formatear archivos

```bash
make format
```
