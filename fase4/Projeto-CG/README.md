# Projeto de Computação Gráfica - Fase 4

Este projeto consiste num gerador de primitivas gráficas e num motor de visualização 3D com suporte a iluminação, texturas e materiais.

## Pré-requisitos

* **CMake** (versão 3.10 ou superior)
* **OpenGL** e **GLUT** (no macOS, já vêm com o sistema)
* **GLEW**
* **DevIL** — biblioteca de carregamento de imagens para texturas
  ```bash
  # macOS
  brew install devil

  # Linux
  sudo apt install libdevil-dev
  ```

## Como Compilar

1. Entra na pasta do projeto.
2. Cria e entra na pasta de build:
   ```bash
   mkdir build && cd build
   ```
3. Configuração e compilação:
   ```bash
   cmake ..
   make
   ```

## Como Usar

### 1. Gerar Modelos

Dentro da pasta `build/`, usa o `generator` para gerar os ficheiros `.3d`. Os modelos são guardados automaticamente em `../models/`.

**Primitivas do Sistema Solar:**
```bash
./generator sphere 1 40 20 sphere_unit.3d
./generator torus 1.0 0.05 120 20 torus_ring_unit.3d
./generator patch teapot.patch 10 bezier_10.3d
```

**Primitivas dos testes:**
```bash
./generator sphere 1 8 8 sphere_1_8_8.3d
./generator sphere 1 10 10 sphere_1_10_10.3d
./generator cone 1 2 4 3 cone_1_2_4_3.3d
./generator box 2 3 box_2_3.3d
./generator plane 2 3 plane_2_3.3d
```

> **Nota:** Os ficheiros `.3d` da Fase 4 têm um formato novo — cada vértice ocupa 3 linhas (posição, normal, coordenada de textura). É necessário regenerar todos os modelos das fases anteriores.

### 2. Texturas

Coloca os ficheiros de textura em `../textures/`. O motor suporta `.jpg` e `.png`.

Para o Sistema Solar recomenda-se descarregar as texturas em 2K de (https://www.solarsystemscope.com/textures/):

```
sun.jpg  mercury.jpg  venus.jpg  earth.jpg  moon.jpg
mars.jpg  jupiter.jpg  saturn.jpg  uranus.jpg  neptune.jpg
```

### 3. Executar o Motor

O motor recebe um ficheiro XML como argumento:

```bash
./engine "../scenes/solar_system_fase4.xml"
./engine "../test files/test_files_phase_4/test_4_1.xml"
```

---

## Controlos e Navegação

O motor suporta dois modos de câmara alternáveis com a tecla `V`.

### Câmara SPHERICAL (orbital)

| Teclas | Ação |
| :--- | :--- |
| `Setas ← / →` | Rodar horizontalmente |
| `Setas ↑ / ↓` | Rodar verticalmente |
| `W` | Zoom in |
| `S` | Zoom out |
| `Scroll do rato` | Zoom in / out |
| `Drag botão esquerdo` | Rodar câmara |

### Câmara FREE (livre)

| Teclas | Ação |
| :--- | :--- |
| `W / S` | Mover para a frente / trás |
| `A / D` | Strafe esquerda / direita |
| `+ / -` | Subir / descer |
| `Setas ← / →` | Rodar olhar horizontalmente |
| `Setas ↑ / ↓` | Rodar olhar verticalmente |
| `Scroll do rato` | Avançar / recuar |
| `Drag botão esquerdo` | Mouse-look |

### Comandos Gerais

| Tecla | Ação |
| :--- | :--- |
| `V` | Alternar modo SPHERICAL / FREE |
| `F` | Modo sólido (fill) |
| `L` | Modo wireframe |
| `P` | Modo pontos |
| `C` | Mostrar / esconder trajetórias Catmull-Rom |
| `N` | Mostrar / esconder normais |
| `X` | Mostrar / esconder eixos |
| `SPACE` | Pausar / resumir animação |
| `ESC` | Fechar a janela |

---

## Formato do ficheiro `.3d` (Fase 4)

Cada vértice ocupa 3 linhas consecutivas:

```
<nº de vértices>
px py pz       ← posição
nx ny nz       ← normal (vetor unitário)
u v            ← coordenadas de textura
...
```

## Formato do XML de cena

```xml
<world>
  <window width="800" height="800"/>
  <camera> ... </camera>

  <lights>
    <light type="point"       posx="0" posy="0" posz="0"/>
    <light type="directional" dirx="1" diry="0" dirz="0"/>
    <light type="spot"        posx="0" posy="5" posz="0"
                              dirx="0" diry="-1" dirz="0" cutoff="30"/>
  </lights>

  <group>
    <transform>
      <translate x="0" y="0" z="0"/>
      <rotate angle="45" x="0" y="1" z="0"/>
      <scale x="1" y="1" z="1"/>
      <!-- Animação Catmull-Rom -->
      <translate time="10" align="true">
        <point x="0" y="0" z="5"/>
        ...
      </translate>
      <!-- Rotação animada -->
      <rotate time="5" x="0" y="1" z="0"/>
    </transform>
    <models>
      <model file="sphere_unit.3d">
        <texture file="earth.jpg"/>
        <color>
          <diffuse  R="100" G="140" B="200"/>
          <ambient  R="5"   G="10"  B="20"/>
          <specular R="200" G="200" B="255"/>
          <emissive R="0"   G="0"   B="0"/>
          <shininess value="60"/>
        </color>
      </model>
    </models>
    <group> ... </group>
  </group>
</world>
```