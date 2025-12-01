# 🎮 Traffic Racer - Instrucciones de Ejecución

## ✅ Estado Actual
- **Compilación:** ✅ Completada exitosamente
- **Ejecutable:** `TrafficRacer` (82 KB)
- **Plataforma:** Linux x86-64
- **Estado en servidor:** Ejecutándose correctamente

## 📥 Instalación en tu PC Linux

### 1. Instala las dependencias necesarias
```bash
sudo apt update
sudo apt install -y libglu1-mesa freeglut3 libglew2.2
```

### 2. Descarga los archivos
Desde el servidor de desarrollo:
```bash
# Descarga el ejecutable compilado
scp user@servidor:/workspaces/3H252Projecto24310361-24310357/Traffic-Racer/TrafficRacer ~/traffic-racer/

# Descarga los assets del juego
scp -r user@servidor:/workspaces/3H252Projecto24310361-24310357/Traffic-Racer/models ~/traffic-racer/
scp -r user@servidor:/workspaces/3H252Projecto24310361-24310357/Traffic-Racer/textures ~/traffic-racer/
scp -r user@servidor:/workspaces/3H252Projecto24310361-24310357/Traffic-Racer/Sounds ~/traffic-racer/
```

### 3. Dale permisos de ejecución
```bash
chmod +x ~/traffic-racer/TrafficRacer
```

### 4. Ejecuta el juego
```bash
cd ~/traffic-racer
./TrafficRacer
```

## 🎮 Controles del Juego
- **Flechas / WASD:** Mover el auto
- **Espacio:** Acelerar/Frenar
- **ESC:** Salir del juego

## 📋 Requisitos del Sistema
- **SO:** Linux (Ubuntu/Debian)
- **Arquitectura:** x86-64
- **RAM:** Mínimo 512 MB
- **GPU:** Con soporte OpenGL 2.1+
- **Dependencias gráficas:** OpenGL, GLU, GLUT, GLEW

## 🔧 Compilación Manual (Opcional)
Si necesitas recompilar:
```bash
cd traffic-racer
g++ -std=c++17 OpenGLMeshLoader19.cpp GLTexture.cpp Model_3DS.cpp -I. -lGL -lGLU -lglut -lGLEW -o TrafficRacer
```

## ⚠️ Solución de Problemas

### "command not found: ./TrafficRacer"
```bash
chmod +x TrafficRacer
./TrafficRacer
```

### "failed to open display"
Necesitas un servidor X activo (estás en un desktop Linux):
```bash
# Si estás en SSH, usa X forwarding
ssh -X user@servidor
```

### "error while loading shared libraries"
Instala las librerías faltantes:
```bash
sudo apt install libglu1-mesa freeglut3 libglew2.2
```

### Assets no se cargan
Asegúrate de ejecutar desde la carpeta correcta:
```bash
cd traffic-racer  # Debe haber carpetas: models/, textures/, Sounds/
./TrafficRacer
```

## 📊 Especificaciones Técnicas
- **Lenguaje:** C++ (C++17 standard)
- **API Gráfica:** OpenGL
- **Librería de ventanas:** GLUT (FreeGLUT)
- **Loader de modelos 3D:** Formato .3DS personalizado
- **Carga de texturas:** BMP y TGA (portátil en Linux)
- **Audio:** WAV (sin sonido actualmente en Linux - stub)

## 🎯 Proyecto
- **Nombre:** Traffic Racer 3D
- **Tipo:** Juego de carreras arcade
- **Licencia:** Académica (Universidad)
- **Portado a Linux:** Sí ✅

---
**¡Disfruta el juego!** 🚗💨
