_Leia-me em [português](README_pt_BR.md). Read me in [english](README.md)._

# wiRedPanda ![Todos los lanzamientos de GitHub](https://img.shields.io/github/downloads/gibis-unifesp/wiredpanda/total?style=flat-square) ![Lanzamiento de GitHub (último por fecha)](https://img.shields.io/github/v/release/gibis-unifesp/wiredpanda?style=flat-square) ![GitHub](https://img.shields.io/github/license/gibis-unifesp/wiredpanda?style=flat-square) [![codecov](https://codecov.io/gh/GIBIS-UNIFESP/wiRedPanda/branch/master/graph/badge.svg?token=5YBYB4J705)](https://codecov.io/gh/GIBIS-UNIFESP/wiRedPanda) <a href="https://hosted.weblate.org/engage/wiredpanda/"><img src="https://hosted.weblate.org/widget/wiredpanda/svg-badge.svg" alt="Estado de la traducción" /></a>

wiRedPanda es un software gratuito diseñado para ayudar a los estudiantes a aprender sobre circuitos lógicos y simularlos de una manera fácil y amigable.

Las principales características del software son:

- Funciona en Windows, Linux y macOS 14.4 o posterior;
- Simulación lógica en tiempo real;
- Interfaz amigable;
- Es intuitivo y fácil de usar;
- Exporta tu trabajo como una imagen o un PDF.

![Pantalla principal](https://gibis-unifesp.github.io/wiRedPanda/demo.gif)

## Descargas

Los binarios compilados para Windows, Linux y macOS están disponibles en la [página de lanzamientos](https://github.com/GIBIS-UNIFESP/wiRedPanda/releases).

## Compilando

**Requisitos**:

- CMake 3.27+
- Qt 6.8+ (con módulos Multimedia, Svg)
- Compilador C++ con soporte para C++20
- zlib: el del sistema en Linux y macOS (`zlib1g-dev` en Debian y Ubuntu), compilado desde el código fuente en Windows y WebAssembly
- Sistema de compilación Ninja:
  - Windows: `choco install ninja` o `scoop install ninja`
  - Linux: `apt install ninja-build` o `yum install ninja-build`
  - macOS: `brew install ninja`

```bash
git clone https://github.com/GIBIS-UNIFESP/wiredpanda
cd wiredpanda
cmake --preset release
cmake --build --preset release
```

Este proceso podría llevar un tiempo. Una vez concluido, el binario se ubicará en `build-release/wiredpanda` en Linux, `build-release/wiredpanda.app/Contents/MacOS/wiredpanda` en macOS, o `build-release/wiredpanda.exe` en Windows.

Para obtener instrucciones de compilación detalladas, consulte [BUILD.md](BUILD.md) o visite la [wiki](https://github.com/GIBIS-UNIFESP/wiRedPanda/wiki/How-to-setup-environment).

## Hoja de ruta

Consulta nuestra [hoja de ruta del proyecto](https://github.com/orgs/GIBIS-UNIFESP/projects/1) para ver las características planificadas, el estado actual del desarrollo y cómo puedes contribuir al futuro de wiRedPanda.

## Traducción

Puedes ayudar a traducir wiRedPanda a otros idiomas. Utilizamos la plataforma [Weblate](https://hosted.weblate.org/projects/wiredpanda/wiredpanda) para gestionar las traducciones.

También puedes contribuir bifurcando este repositorio y añadiendo las traducciones manualmente.

Las traducciones se encuentran en el directorio [App/Resources/Translations](https://github.com/GIBIS-UNIFESP/wiRedPanda/tree/master/App/Resources/Translations).

<a href="https://hosted.weblate.org/engage/wiredpanda/">
<img src="https://hosted.weblate.org/widget/wiredpanda/wiredpanda/multi-auto.svg" alt="Estado de la traducción" />
</a>

## Historial de Estrellas

<a href="https://www.star-history.com/?repos=GIBIS-UNIFESP%2FwiRedPanda&type=date&legend=top-left">
<picture>
<source media="(prefers-color-scheme: dark)" srcset="https://api.star-history.com/chart?repos=GIBIS-UNIFESP/wiRedPanda&type=date&theme=dark&legend=top-left&sealed_token=U2xfd63gLfdN7hNXCqP_s6FCeboyNACDWqEoE53Q-AGtfVCOHJMCJ9Ee1sLr5iCKj7j0VPS5PnySLjVDJjCpaL8yfvKVId5e1JSqHf17ByJ1ZoRqqB7dcA" />
<source media="(prefers-color-scheme: light)" srcset="https://api.star-history.com/chart?repos=GIBIS-UNIFESP/wiRedPanda&type=date&legend=top-left&sealed_token=U2xfd63gLfdN7hNXCqP_s6FCeboyNACDWqEoE53Q-AGtfVCOHJMCJ9Ee1sLr5iCKj7j0VPS5PnySLjVDJjCpaL8yfvKVId5e1JSqHf17ByJ1ZoRqqB7dcA" />
<img alt="Gráfico histórico de estrellas" src="https://api.star-history.com/chart?repos=GIBIS-UNIFESP/wiRedPanda&type=date&legend=top-left&sealed_token=U2xfd63gLfdN7hNXCqP_s6FCeboyNACDWqEoE53Q-AGtfVCOHJMCJ9Ee1sLr5iCKj7j0VPS5PnySLjVDJjCpaL8yfvKVId5e1JSqHf17ByJ1ZoRqqB7dcA" />
</picture>
</a>

[![Estado del empaquetado](https://repology.org/badge/vertical-allrepos/wiredpanda.svg)](https://repology.org/project/wiredpanda/versions)

## Licencia

wiRedPanda tiene licencia bajo la [Licencia pública general de GNU, versión 3.0](http://www.gnu.org/licenses/).

Consulte [`LICENSE`](LICENSE) para obtener el texto completo de la licencia.

```text
Copyright (C) 2026 - Davi Morales, Fábio Cappabianco, Lucas Lellis, Rodrigo Torres y Vinícius Miguel.

Este programa es software libre: puedes redistribuirlo y/o modificar
bajo los términos de la Licencia Pública General GNU publicada por
la Free Software Foundation, ya sea la versión 3 de la Licencia, o
(a su elección) cualquier versión posterior.

Este programa se distribuye con la esperanza de que sea útil,
pero SIN NINGUNA GARANTIA; sin siquiera la garantía implícita de
COMERCIABILIDAD o IDONEIDAD PARA UN FIN DETERMINADO. Ver el
Licencia Pública General GNU para más detalles.

Debería haber recibido una copia de la Licencia Pública General GNU
junto con este programa. Si no, consulte http://www.gnu.org/licenses/.
```
