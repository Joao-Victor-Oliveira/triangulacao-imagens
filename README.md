# triangulate_image

Aproxima uma imagem em tons de cinza por uma triangulação de Delaunay (representada como halfedge)
e imprime o RMSE entre a imagem original e a aproximada.

## Dependências

- CMake >= 3.10
- Compilador C++17
- OpenCV (core, imgproc, imgcodecs) — no Ubuntu: `sudo apt install libopencv-dev`

## Compilação

```
mkdir build
cd build
cmake ..
cmake --build . -j
```

## Execução

```
./triangulate_image <caminho_imagem> <numero_de_vertices>
```

Exemplo:

```
./triangulate_image ../imagens/liao.jpg 20000
```

A imagem aproximada é salva em `output.png` no diretório atual e o RMSE é impresso no terminal.

## Etapas

1. Leitura da imagem em tons de cinza.
2. Laplaciano da imagem e módulo dos valores.
3. Normalização: cada pixel é multiplicado por (n − 3) e dividido pela soma total.
4. Escolha dos vértices: os 4 cantos e um percurso em serpentina acumulando os valores normalizados;
   sempre que o acumulado chega a 1, o pixel vira vértice.
5. Delaunay incremental com flips de arestas (Lawson), partindo do retângulo da imagem.
6. Rasterização: em cada triângulo, plano ajustado por mínimos quadrados sobre os pixels internos
   (a interpolação linear dos vértices também está implementada em `interpolacao.cpp`).
7. Gravação de `output.png` e cálculo do RMSE.
