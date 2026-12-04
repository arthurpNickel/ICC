# Cola ICC (prova prática 04/12)

Dec 3, 2026 · @Arthur

# 1. Execução, LIKWID e Makefile

## 1.1 Comandos

### Acesso / arquivos

| Comando | O que faz |
| --- | --- |
| `ssh <login>@macalan.c3sl.ufpr.br` | entra no servidor de entrada |
| `ssh h29` (de dentro do macalan) | entra na máquina do lab (h29, h33…) |
| `ssh -J <login>@macalan.c3sl.ufpr.br <login>@h29` | os dois saltos num comando só |
| `exit` / Ctrl+D | sai / volta um nível |
| `scp -r PROVA_PRATICA_ICC <login>@macalan.c3sl.ufpr.br:~/` | copia pasta PC → DINF (rodar no PC) |
| `scp <login>@macalan.c3sl.ufpr.br:~/PROVA_PRATICA_ICC/*.txt .` | traz resultados DINF → PC (rodar no PC) |
| `who` / `uptime` / `top` | ver se a máquina está livre (load baixo) |
| `tar -czvf entrega.tar.gz pasta/` | cria .tar.gz da entrega |
| `tar -tzvf entrega.tar.gz` | lista conteúdo (conferir antes de entregar) |
| `tar -xzvf arq.tar.gz` | extrai |

### Ambiente LIKWID

| Comando | O que faz |
| --- | --- |
| `which likwid-perfctr` | mostra onde está o LIKWID: `<DIR>/bin/likwid-perfctr` ⇒ LIKWID\_HOME=`<DIR>` (caminho no DINF não confirmado; `/home/soft/likwid` é palpite do slide 16) |
| `export LIKWID_HOME=<DIR>` | guarda o caminho numa variável |
| `export PATH=$LIKWID_HOME/bin:$LIKWID_HOME/sbin:$PATH` | acha os comandos likwid-\* |
| `export LD_LIBRARY_PATH=$LIKWID_HOME/lib:$LD_LIBRARY_PATH` | acha liblikwid.so ao executar |
| `likwid-topology -g -c > topologia.txt` | arquitetura (cores, caches); -g desenho, -c detalhes de cache |
| `likwid-perfctr -a` | lista grupos (FLOPS\_DP, L2CACHE, L3CACHE, ENERGY…) |
| `likwid-perfctr -e` | lista eventos/contadores |
| `likwid-perfctr -H -g L2CACHE` | ajuda do grupo: métricas e fórmulas |

### Frequência

| Comando | O que faz |
| --- | --- |
| `likwid-setFrequencies -g performance -c 3` | fixa clock máximo no core 3 (ANTES de medir) |
| `likwid-setFrequencies -p` | mostra estado atual (conferir) |
| `likwid-setFrequencies -g powersave -c 3` | volta ao normal (NO FIM) |

### Compilar

| Comando | O que faz |
| --- | --- |
| `make` | compila (regra all) |
| `make clean` / `make purge` | apaga .o / .o + executável |
| `make LIKWID_HOME=/usr/local` | troca o caminho sem editar o Makefile |
| `make -B` | força recompilar tudo |
| `make -n` | só mostra os comandos, não executa |
| `gcc -O3 -mavx2 -march=native -DLIKWID_PERFMON -I$LIKWID_HOME/include labSisLin.c linear.c utils.c -o labSisLin -L$LIKWID_HOME/lib -llikwid -lm` | compilação manual (plano B) |
| `gcc ... -fopt-info-vec` / `-fopt-info-vec-missed` | mostra laços vetorizados / não vetorizados |

### Executar / medir

| Comando | O que faz |
| --- | --- |
| `./labSisLin < teste.dat` | roda sem LIKWID (entrada por redirecionamento) |
| `likwid-perfctr -C 3 -g FLOPS_DP -m ./labSisLin < teste.dat > saida_FLOPS_DP.txt` | mede regiões marcadas, grupo FLOPS\_DP, core 3 |
| `likwid-perfctr -C 3 -g L2CACHE -m ./labSisLin < teste.dat > saida_L2CACHE.txt` | idem, L2CACHE |
| `likwid-perfctr -C 3 -g GRUPO ./prog` | sem -m = mede o programa INTEIRO |
| `... -O` | saída em CSV (vírgulas) em vez de tabela |
| `... -o arq.csv` / `-o arq.txt` | grava saída do LIKWID em arquivo (formato pela extensão) |
| `cmd \| tee saida.txt` | mostra na tela E salva |
| `/usr/bin/time ./prog < in` | tempo user/system/elapsed do programa todo |

- `-C 3` = fixa E mede core 3 (maiúsculo!). `-c` só mede, não fixa.
- `-g` = 1 grupo por execução.
- Tudo depois de `./prog` é argumento do programa.

### Filtrar → tabela `n valor`

Regiões com nome `base_n` (ex. `gauss_405`, via `markerName("gauss", n)`).

```bash
# conferir rápido
grep -E "Region|DP \[MFLOP/s\]|miss ratio|call count" saida_FLOPS_DP.txt

# MFLOP/s: n  DP  AVX_DP
awk -F'|' '/^Region/ {split($1,a,"[_,]"); n=a[2]} /^\| +DP \[MFLOP\/s\]/ {gsub(/ /,"",$3); dp=$3} /AVX DP \[MFLOP\/s\]/ {gsub(/ /,"",$3); print n, dp, $3}' saida_FLOPS_DP.txt | sort -n

# L2 miss ratio: n  ratio
awk -F'|' '/^Region/ {split($1,a,"[_,]"); n=a[2]} /L2 miss ratio/ {gsub(/ /,"",$3); print n, $3}' saida_L2CACHE.txt | sort -n

# tempo (se imprimiu "TEMPO n ms")
grep "^TEMPO" saida_FLOPS_DP.txt | awk '{print $2, $3}'
```

- `> tabela.txt` no fim para salvar. `sort -n` = ordena por n.
- Com `-O` (CSV) os filtros mudam: separar por vírgula (`awk -F,`). Conferir formato antes.

### Consulta rápida na saída (sem montar tabela)

| Comando | O que faz |
| --- | --- |
| `grep -n "Region" saida.txt` | lista as regiões e a linha de cada uma |
| `sed -n '/Region gauss_405/,/^Region/p' saida.txt` | mostra só o bloco de uma região |
| `grep -A 50 "Region gauss_405" saida.txt` | idem, 50 linhas a partir da região |
| `grep -E "Region\|call count\|Runtime\|DP \[MFLOP/s\]" saida_FLOPS_DP.txt` | resumo FLOPS: região, chamadas, tempo, MFLOP/s |
| `grep -E "Region\|miss ratio" saida_L2CACHE.txt` | resumo cache por região |
| `grep -i "mflop" saida.txt` | `-i` ignora maiúsc./minúsc. |
| `less saida.txt` → `/Region` | busca dentro do arquivo: `n` próxima, `N` anterior, `q` sai |

O que olhar em cada grupo:

- **FLOPS\_DP:** `DP [MFLOP/s]` (maior = melhor); `AVX DP [MFLOP/s]` (0 = não vetorizou com AVX); `Packed` × `Scalar [MUOPS/s]` (vetorial × escalar).
- **L2CACHE / L3CACHE:** `L2 miss ratio` / `L3 miss ratio` (menor = melhor).
- **ENERGY:** `Energy [J]`, `Power [W]`.
- **Qualquer grupo:** `Runtime (RDTSC) [s]` / `RDTSC Runtime [s]` (tempo da região, total das chamadas); `call count`; `CPI` (menor = melhor).
- Comparar versões: mesmo n, mesmo grupo, lado a lado (`grep` nas duas saídas).

### Script: tabela para analise.txt (testado com a saída FLOPS\_DP real)

**Como usar**

1. Copie `tab.sh` e `cmp.sh` do doc e rode `chmod +x tab.sh cmp.sh`.
2. Para cada saída, rode `./tab.sh saida_FLOPS_DP_v1.txt "$F" >> analise.txt`. O `F` é a lista de métricas separadas por `;`, e o bloco pronto está no doc.
3. Para comparar versões, rode `./cmp.sh saida_v1.txt saida_v2.txt "RDTSC Runtime [s]" >> analise.txt`. Ele mostra v1, v2 e v2/v1 de cada região.

**O que mudar na prova**

- Troque o nome dos arquivos de saída pelos seus.
- Escreva as métricas com o nome exato da 1ª coluna do LIKWID, porque um nome errado deixa a coluna vazia. O doc já tem os nomes de FLOPS\_DP, L2CACHE, L3CACHE e ENERGY.
- O nome das regiões não precisa mudar, porque o script lê qualquer uma (`gauss_N`, `retro_N`).
- Meça um core só (`-C 3`).
- Para o tempo, use `RDTSC Runtime [s]`, que já soma as 6 chamadas

**tab.sh**: uma linha por região, uma coluna por métrica (qualquer grupo). Nome da métrica = exatamente como aparece na 1ª coluna da tabela do LIKWID.

```bash
#!/bin/bash
# uso: ./tab.sh <saida_likwid.txt> "<metrica1;metrica2;...>"
awk -F'|' -v lista="$2" '
BEGIN { nm = split(lista, M, ";"); printf "%-12s", "regiao"; for (i=1;i<=nm;i++) printf " | %s", M[i]; print "" }
/^Region/ { split($1, a, "[ ,]"); r = a[2]; ordem[++nr] = r }
{ k = $2; gsub(/^ +| +$/, "", k); v = $3; gsub(/ /, "", v); val[r, k] = v }
END { for (j=1;j<=nr;j++) { r = ordem[j]; printf "%-12s", r; for (i=1;i<=nm;i++) printf " | %s", val[r, M[i]]; print "" } }
' "$1"
```

**cmp.sh**: uma métrica, v1 × v2 lado a lado + razão v2/v1 (speedup de tempo = v1/v2).

```bash
#!/bin/bash
# uso: ./cmp.sh <saida_v1.txt> <saida_v2.txt> "<metrica>"
m() { awk -F'|' -v m="$2" '/^Region/{split($1,a,"[ ,]"); r=a[2]} {k=$2; gsub(/^ +| +$/,"",k)} k==m {v=$3; gsub(/ /,"",v); print r, v}' "$1"; }
echo "regiao | v1 | v2 | v2/v1   ($3)"
join <(m "$1" "$3" | sort) <(m "$2" "$3" | sort) | sort -t_ -k2 -n | awk '{printf "%s | %s | %s | %.2f\n", $1, $2, $3, ($2 != 0 ? $3/$2 : 0)}'
```

Montar a analise.txt:

```bash
chmod +x tab.sh cmp.sh
F="RDTSC Runtime [s];call count;DP [MFLOP/s];AVX DP [MFLOP/s];CPI;Vectorization ratio [%]"
{ echo "== FLOPS_DP v1 =="; ./tab.sh saida_FLOPS_DP_v1.txt "$F"; echo
  echo "== FLOPS_DP v2 =="; ./tab.sh saida_FLOPS_DP_v2.txt "$F"; echo
  echo "== L2CACHE v1 ==";  ./tab.sh saida_L2CACHE_v1.txt "RDTSC Runtime [s];L2 miss ratio;L2 miss rate;L2 request rate"; echo
  ./cmp.sh saida_FLOPS_DP_v1.txt saida_FLOPS_DP_v2.txt "RDTSC Runtime [s]"; echo
  ./cmp.sh saida_FLOPS_DP_v1.txt saida_FLOPS_DP_v2.txt "DP [MFLOP/s]"; } >> analise.txt
```

Nomes de métrica por grupo (conferir na saída):

| Grupo | Métricas |
| --- | --- |
| todos | `RDTSC Runtime [s]`; `call count`; `CPI`; `Clock [MHz]` |
| FLOPS\_DP | `DP [MFLOP/s]`; `AVX DP [MFLOP/s]`; `Packed [MUOPS/s]`; `Scalar [MUOPS/s]`; `Vectorization ratio [%]` |
| L2CACHE | `L2 miss ratio`; `L2 miss rate`; `L2 request rate` |
| L3CACHE | `L3 miss ratio`; `L3 miss rate`; `L3 request rate` |
| L3 / MEM | `L3 data volume [GBytes]` / `Memory data volume [GBytes]`; `... bandwidth [MBytes/s]` |
| ENERGY | `Energy [J]`; `Power [W]` |

- Use `RDTSC Runtime [s]` (Region Info, 6 casas) e não `Runtime (RDTSC) [s]` (perde precisão: 0.0006). É o total das 6 chamadas.
- Métrica com nome errado = coluna vazia. Copiar o nome da saída.
- `>>` acrescenta; `>` apaga a analise.txt antes.
- Mais de um core no `-C` muda a tabela (colunas STAT): o script assume 1 core.

## 1.2 Makefile pronto

Arquivo testado: tutorial-likwid/Makefile (mesmo conteúdo, aqui com mais comentários). Linhas de comando começam com TAB.

```make
# ===== Makefile - labSisLin (ICC) =====

# nome do executável
PROG = labSisLin
# um .o para cada .c do programa
OBJS = labSisLin.o linear.o utils.o
# compilador
CC = gcc

# onde o LIKWID está instalado (conferir: which likwid-perfctr -> tirar /bin/likwid-perfctr)
# ?= só define se não vier de fora: make LIKWID_HOME=/usr/local
LIKWID_HOME ?= /home/soft/likwid

# flags exigidas: otimização + AVX2 + CPU local
CFLAGS = -O3 -mavx2 -march=native
# -DLIKWID_PERFMON liga as macros; -I acha o likwid.h
CFLAGS += -DLIKWID_PERFMON -I$(LIKWID_HOME)/include
# -L: onde está a liblikwid.so
LDFLAGS = -L$(LIKWID_HOME)/lib
# bibliotecas: SEMPRE no fim da linha de ligação
LDLIBS = -llikwid -lm

# 1a regra = padrão: "make" sozinho constrói o executável
all: $(PROG)

# liga os .o -> executável ($@ = alvo, $^ = todas as dependências)
$(PROG): $(OBJS)
	$(CC) -o $@ $^ $(LDFLAGS) $(LDLIBS)

# cada X.o sai de X.c; -c = só compila; $< = 1a dependência (o .c)
%.o: %.c linear.h utils.h
	$(CC) $(CFLAGS) -c $<

# apaga objetos
clean:
	rm -f *.o

# apaga objetos + executável
purge: clean
	rm -f $(PROG)

# alvos que não são arquivos
.PHONY: all clean purge
```

Testado com gcc 13: `make -n` gera as linhas certas; sem LIKWID compila e roda.

- Arquivo novo (ex. `linearOpt.c`)? Acrescentar `linearOpt.o` em OBJS (ou trocar `linear.o`).
- Versão sem LIKWID: apagar a linha `CFLAGS += ...` e tirar `-llikwid` e `$(LDFLAGS)` (só funciona com o `#ifdef` de 1.5).
- Ao copiar do doc, conferir se os TABs vieram (senão: missing separator).

### Makefile mínimo (base: 08-Performance Slide 16, likwid-perfctr / Marker API)

```
labSisLin: labSisLin.c linear.c utils.c
	gcc -O3 -march=native -DLIKWID_PERFMON -I/home/soft/likwid/include labSisLin.c linear.c utils.c -o labSisLin -L/home/soft/likwid/lib -llikwid -lm
```

- 2ª linha começa com TAB.
- Rodar: `make`; depois `likwid-perfctr -C 0 -g FLOPS_DP -m ./labSisLin < teste.dat` (no lab: `-C 3`).
- Sem LIKWID: remover `-DLIKWID_PERFMON`, `-I`, `-L`, `-llikwid` (exige o `#ifdef` em volta do include, ver 1.5).

## 1.3 Instrumentação (só lembrete)

```c
#include <likwid.h>                 // topo
LIKWID_MARKER_INIT;                 // 1x, início do main
char *nome = markerName("gauss", n);   // "gauss_405"
LIKWID_MARKER_START(nome);          // logo antes do trecho
rtime_t t = timestamp();
  eliminacaoGauss(A, b, n);
t = timestamp() - t;                // ms
LIKWID_MARKER_STOP(nome);           // mesmo nome
printf("TEMPO %d %lf\n", n, t);     // FORA da região
free(nome);
LIKWID_MARKER_CLOSE;                // 1x, antes do return
```

Só mede se tiver os 3: `-DLIKWID_PERFMON` + `-llikwid` + `likwid-perfctr ... -m`.

## 1.4 Erros comuns

| Erro | Causa → Solução |
| --- | --- |
| `Makefile:N: *** missing separator` | espaços no lugar de TAB → TAB antes do comando |
| `No rule to make target 'x.o'` | nome em OBJS sem `x.c` correspondente → corrigir OBJS |
| `likwid.h: No such file or directory` | -I errado/ausente → `-I$LIKWID_HOME/include` (conferir `which`) |
| `cannot find -llikwid` | -L errado/ausente → `-L$LIKWID_HOME/lib` |
| `undefined reference to 'likwid_markerInit'` (etc.) | `-llikwid` faltando ou antes dos .c/.o → pôr no fim |
| `undefined reference to 'fabs'/'sqrt'` | falta `-lm` → pôr no fim |
| `undefined reference to 'timestamp'`/`'markerName'` | utils.o fora da ligação → incluir em OBJS / na linha gcc |
| `implicit declaration of function 'LIKWID_MARKER_START'` | faltou `#include <likwid.h>` (ou o `#ifdef` de 1.5) |
| `error while loading shared libraries: liblikwid.so` (ao rodar) | `export LD_LIBRARY_PATH=$LIKWID_HOME/lib:$LD_LIBRARY_PATH` |
| `likwid-perfctr: command not found` | `export PATH=...` (ver 1.1) |
| Saída sem nenhuma Region | faltou `-m` ou `-DLIKWID_PERFMON` → recompilar (`make -B`) |
| `Cannot get access to MSRs` / processador não suportado | máquina virtual / sem permissão → usar hXX do lab |
| Contador "already in use" | outra pessoa usando LIKWID na máquina → trocar de hXX |
| `Illegal instruction` | binário `-march=native` de outra máquina → recompilar na própria hXX |
| `warning: ignoring return value of 'scanf'` | aviso do código do prof → ignorar |

## 1.5 Não esquecer

- **Sem E/S dentro da região medida** (scanf, printf, malloc fora de START/STOP e do timestamp).
- **Rodar sem LIKWID:** compilar sem `-DLIKWID_PERFMON` → macros viram vazias. Mas o `#include <likwid.h>` ainda exige o `-I`. Para tirar também `-I` e `-llikwid`, proteger o include (testado: compila e roda sem nenhuma flag do LIKWID):

```c
#ifdef LIKWID_PERFMON
#include <likwid.h>
#else
#define LIKWID_MARKER_INIT
#define LIKWID_MARKER_START(r)
#define LIKWID_MARKER_STOP(r)
#define LIKWID_MARKER_CLOSE
#endif
```

- **Flags de bibliotecas (`-l...`) vêm depois dos arquivos** .c/.o.
- **Montar tabela com likwid-perfctr:** `-O` = saída CSV na tela; `-o arq.csv` = grava em arquivo. (Ou awk na saída normal, 1.1.)
- `-C 3` maiúsculo; core de maior número (3 no lab).
- Nome fixo = soma todas as execuções numa região → usar `markerName(base, n)`; `free` depois.
- teste.dat: cada n aparece 6× → call count = 6; tempo médio = total / 6. MFLOP/s e ratio já são taxas.
- L2CACHE: reportar **miss ratio** (faltas/acessos), não miss rate (faltas/instrução).
- `timestamp()` dá **ms**.
- Variáveis de Makefile: comentário na linha de cima, nunca na mesma linha (espaços entram no valor).
- Salvar saídas em arquivos (`> saida_GRUPO.txt`): vão no .tar.gz.

## 1.6 Guia \[Slide\] → informação

### 08-Performance

- &#91;S3\] Performance = TRABALHO/TEMPO; MFlop/s; contar FLOP com eventos de CPU → LIKWID
- &#91;S6\] `time` (bash) × `/usr/bin/time`: user, system, elapsed
- &#91;S7\] wall-time = diferença de 2 timestamps; recursos exclusivos
- &#91;S9\] gprof: `gcc -pg`, roda, `gprof ./program gmon.out`
- &#91;S10\] +500 eventos, 4–10 contadores → 1 grupo por vez
- &#91;S11\] grupos pré-configurados: BRANCH, CACHE, CLOCK, FLOPS\_DP, FLOPS\_AVX, MEM, ENERGY…
- &#91;S12\] ferramentas: likwid-topology, likwid-bench, likwid-perfctr, likwid-perfscope
- &#91;S13\] `likwid-topology -c -g`
- &#91;S14\] `likwid-perfctr -e` (eventos) / `-a` (grupos); variam por CPU
- &#91;S15\] `likwid-perfctr -C <core> -g <group> <prog>` (todo) / `... -m <prog>` (marcadores)
- &#91;S16\] **Marker API** (INIT/START/STOP/CLOSE, nome sem espaços) + **linha de compilação** `-DLIKWID_PERFMON -I.../include -L.../lib -llikwid`; caminho `/usr/local` ou `/home/soft/likwid` (DINF)
- &#91;S17\] `export PATH=...bin:...sbin` / `export LD_LIBRARY_PATH=...lib`; `modprobe msr` (em casa)
- &#91;S23\] boas práticas: sistema exclusivo, **fixar frequência**, afinidade, checar resultado razoável
- &#91;S29\] `likwid-bench -i <it> -t <bench> -w S0:1000MB:1`

### 09 Otimização básica (código serial), seção "Opções e Diretivas de Compiladores"

- `-O1/-O2/-O3`, `-Ofast`/`-ffast-math`, `-march=native`, `restrict`, `inline`

### 07a Arquitetura de processadores modernos, "Processamento SIMD (restrições)"

- `-march=native -mavx`, `-ftree-vectorize`, `-O3`, `-fopt-info-vec(-missed)`, `-falign-loops=32`

### Enunciado do exercício (matmult), não é slide

- `likwid-setFrequencies -g performance -c 3` / `-g powersave -c 3`; core 3; ssh via macalan

### RESUMÃO: deixar abertos

1. **08-Performance S15–S17** (perfctr, Marker API + compilação, export)
2. **08-Performance S13–S14** (topology, -a/-e)
3. **08-Performance S23** (boas práticas, se pedir análise)
4. (opcional) 09 "Opções de compiladores" / 07a "Processamento SIMD"

# Análise de resultados

## Estrutura do .txt

1. Ambiente: CPU + caches (`likwid-topology -c -g`), gcc + flags, `-C core`, freq fixa?
2. Otimização: o que mudou + efeito esperado (ex. U&J m=4 → linha pivô lida N/4 vezes).
3. Metodologia: região medida (só `eliminacaoGauss`), Ns, grupos, nº repetições.
4. Tabela v1 × v2 por N (+ coluna v2/v1).
5. Análise por métrica + conclusão (1 frase: ganho X vezes PORQUE gargalo Y).

Frase-padrão: métrica → mecanismo HW → linha do código.

## Antes de medir

- Mesmas flags v1/v2. Mesmo `-C`. `-m` + `-DLIKWID_PERFMON`.
- Marcador só no kernel (sem `scanf`). Vários sistemas no mesmo marcador = SOMA → ver call count.
- `diff` da saída X v1 × v2. Testar N ímpar (resíduo).
- Repetir 2–3×.
- Tamanho matriz = N²×8 B → N=64 \~32 KB (L1/L2), 256 \~512 KB (L2), 1000 \~8 MB (L3), 2000 \~32 MB (RAM). Evitar N = potência de 2.

## Métricas

| Grupo | Linha | Melhor = |
| --- | --- | --- |
| todos | Runtime (RDTSC) \[s\] | ↓ (métrica principal) |
| FLOPS\_DP | DP MFLOP/s, Packed/Scalar MUOPS | ↑; packed > 0 = SIMD |
| L2CACHE | L2 miss rate / miss ratio | ↓ |
| L3 | L3 data volume \[GB\], bandwidth | volume ↓ |
| MEM | Memory data volume \[GB\], bandwidth | volume ↓ |
| ENERGY | Energy \[J\], Power \[W\] | J ↓ |

- Volume ↓ e banda ↑ = normal (banda = volume ÷ tempo).
- Miss ratio = misses/requisições; pode ↑ se requisições ↓. Ver absoluto.
- FLOPs total (MFLOP/s × t) ≈ (2/3)N³, igual v1/v2. Senão: erro.
- Pico P = n\_core × F × S × clock (07a).
- Gauss laço interno: 2 FLOP / 3 acessos double → memory-bound p/ N grande.

## Cenários

| Visto | Por quê |
| --- | --- |
| v2 ↓ tempo, ↓ volume L3/MEM | reuso A\[i\]\[j\] em registrador (esperado) |
| ganho só N grande | N pequeno já cabe em cache |
| v2 = ou pior | -O3 já otimizou; m alto → spilling, + linhas em cache, TLB, thrashing (10: sl 19, 26) |
| MFLOP/s ↑, tempo = | total FLOPs mudou / mediu região errada (08: sl 4) |
| packed ≈ 0 | sem SIMD: aliasing (`restrict`), if, dependência |
| energia ↓, potência ↑ | CPU mais ocupada, menos tempo |
| 0 / nan / 1e-308 | grupo não suportado, marcador errado → descartar e dizer |

## Notas

Coletar dados

- Repetir 2 ou 3 vezes os testes
- Conferir saída das 2 versões

Métricas

- Volume x banda
- Miss ratio x total de misses
- Só em N grande
- “Ciladas”

Armadilhas

- Regiões somadas
- N potência de 2

## Slides

08: sl 3–4 (métrica), 6–7 (tempo), 13–17 (LIKWID), 18–24 (boas práticas) · 10: sl 2–4 (CL, B\_C), 7 (thrashing), 13 (O(N²)), 16–19 e 24–26 (U&J), 27–29 e 33–35 (blocking) · parte\_7: memory/cache/CPU-bound · parte\_9: spilling, `restrict`, flags

# Interpolação / Ajuste / Integração (segurança)

## Interpolação (Parte 11)

- n+1 pontos → grau n; passa EXATO nos pontos; polinômio único.
- Lagrange: P(x)=Σ yᵢ·ℓᵢ(x), ℓᵢ=∏\_{j≠i}(x−xⱼ)/(xᵢ−xⱼ). O(n²)/ponto.
- Newton: d₀+d₁(x−x₀)+d₂(x−x₀)(x−x₁)…; dᵢ = dif. divididas f\[xᵢ..xⱼ\]=(f\[dir\]−f\[esq\])/(xⱼ−xᵢ). Coef O(n²) 1x, avaliar O(n) (Horner).
- Erro: f⁽ⁿ⁺¹⁾(ξ)/(n+1)! · ∏(x−xᵢ). Grau alto + equiespaçado → Runge.
- Splines: grau p por trecho, derivadas contínuas até p−1. Quadr.: 3n incógn. = 2n interp + (n−1) deriv + a₁=0. Cúbica natural: S″=0 nas pontas → tridiagonal O(n).

```c
/* Newton: d = copia de y */
for (k=1;k<n;++k) for (i=n-1;i>=k;--i) d[i]=(d[i]-d[i-1])/(x[i]-x[i-k]);
p=d[n-1]; for (k=n-2;k>=0;--k) p=p*(xa-x[k])+d[k];
```

## Ajuste MMQ (Parte 12)

- min Σ(g(xᵢ)−yᵢ)²; g=Σαₖgₖ (linear nos α). Normais (sl 35): Σₖ αₖ·Σᵢgₖgⱼ = Σᵢ yᵢgⱼ → sistema m×m → Gauss.
- Polinômio: A\[r\]\[c\]=Σxᵢ^(r+c), b\[r\]=Σyᵢxᵢʳ (sl 53–54). Montar O(n·m), resolver O(m³).
- Ex. sl 36–43: (2,4)(2,6)(3,6)(3,8) → 4α₁+10α₂=24; 10α₁+26α₂=62 → g=1+2x.
- Linearizar: exp αe^(βx) → ln y (sl 62–76); potência → ln y, ln x (sl 77); crescimento αx/(β+x) → 1/y, 1/x (sl 78).
- Somas grandes (anos \~1900, 10¹⁴) → mal condicionado; usar x−x\_ref.

## Integração (Parte 13)

- h=(b−a)/n, xᵢ=a+i·h (não x+=h).
- Trapézios: h/2·\[f₀+2f₁+…+2fₙ₋₁+fₙ\]; |E|≤n·h³·max|f″|/12 (erro \~h²).
- Simpson 1/3 (n PAR): h/3·\[f₀+4f₁+2f₂+4f₃+…+4fₙ₋₁+fₙ\]; |E|≤n·h⁵·max|f⁽⁴⁾|/180 (erro \~h⁴). n ímpar: 1º trapézio + Simpson.
- Ex. ∫₀¹e^(−x²)=0,7468241: trap n=130 (erro≤1e−5), Simpson n=10 → 0,7468249.
- n grande demais → arredondamento domina.

## Se cair na prática

- Marcar: laço duplo Lagrange/Newton; montagem MMQ e resolução separadas; laço da soma (trap/Simpson). FLOPS\_DP; MMQ n grande → L2CACHE/MEM.
- Otimizar: 4 acumuladores + resto (n%4); tirar if(j!=i) (2 laços); num/den separados e 1 divisão; invariantes fora (h, h/3); Simpson 1 laço passo 2; pot. por multiplicação, nunca pow().
- Trap/Simpson/Lagrange = compute bound; montagem MMQ = memory bound; resultado muda na última casa após unroll = ordem das somas.

## Erros do simulado

- U&J: pivoteamento **fora** do laço k, igual ao original. Só mexer no laço pedido.
- U&J vetorizar: ponteiros locais `double * restrict Ai = A[i], *A0 = A[k] ...` (sem isso gcc não vetoriza: aliasing `double**`). Fator 4.
- `LIKWID_MARKER_INIT`/`CLOSE` no **main** (1x). START/STOP só em volta de `eliminacaoGauss`.
- `likwid-perfctr ... -m` → conferir `grep Region saida.txt`. Sem Region = faltou `-m`.
- Mesmas flags nas 2 versões: `-O3 -march=native`. `AVX DP = 0` = faltou `-march=native`.
- Um Makefile, 2 alvos (`linear.c` / `linear_otim.c`). Não copiar pasta com .dat.
- `printf("# TEMPO n=%d: %.6f ms\n", n, t)` — timestamp é **ms**. Diferenças em %.
- Análise: olhar 1º `Vectorization ratio`, depois MFLOP/s, L2 miss ratio, tempo.
- Testar: `./original < teste.dat | grep X > a; ./otimizado < teste.dat | grep X > b; diff a b`
- Entrega: `tar czf entrega.tar.gz --exclude='*.dat' Makefile *.c *.h resultados analise.txt`

**Script de medição** (`bash roda.sh`, troque teste.dat se preciso):

```bash
#!/bin/bash
# roda.sh
mkdir -p resultados
for v in original otimizado; do
  for g in FLOPS_DP L2CACHE; do
    likwid-perfctr -C 3 -g $g -m ./$v < teste.dat > resultados/${v}_${g}.txt
  done
done
grep -c Region resultados/*.txt   # tem que dar > 0 em todos
```

```bash
# números que importam
grep -E "Region|DP \[MFLOP|Vectorization|miss ratio" resultados/*.txt
grep TEMPO resultados/original_FLOPS_DP.txt
```

## Otimizações prováveis (código alvo → otimizado → análise)

Regras: U&J no laço EXTERNO; resíduo `k <= n-UF` / `n - n%m`; 1 m (ou acumulador) por linha; `double * restrict` por linha; pivoteamento/erro fora do trecho; -O3 nas duas versões; testar n ímpar.

### Gauss: unroll & jam do laço k

```c
for (int k = i+1; k < n; ++k) {
  double m = A[k][i] / A[i][i];
  A[k][i] = 0.0;
  for (int j = i+1; j < n; ++j) A[k][j] -= A[i][j]*m;
  b[k] -= b[i]*m;
}
```

```c
/* pivoteamento antes, igual ao original */
double * restrict Ai = A[i];
int k;
for (k = i+1; k <= n-4; k += 4) {
  double * restrict A0 = A[k],   * restrict A1 = A[k+1];
  double * restrict A2 = A[k+2], * restrict A3 = A[k+3];
  double m0 = A0[i]/Ai[i], m1 = A1[i]/Ai[i], m2 = A2[i]/Ai[i], m3 = A3[i]/Ai[i];
  A0[i] = A1[i] = A2[i] = A3[i] = 0.0;
  for (int j = i+1; j < n; ++j) {
    double aij = Ai[j];
    A0[j] -= aij*m0; A1[j] -= aij*m1; A2[j] -= aij*m2; A3[j] -= aij*m3;
  }
  b[k] -= b[i]*m0; b[k+1] -= b[i]*m1; b[k+2] -= b[i]*m2; b[k+3] -= b[i]*m3;
}
for (; k < n; ++k) {
  double m = A[k][i] / Ai[i];
  A[k][i] = 0.0;
  for (int j = i+1; j < n; ++j) A[k][j] -= Ai[j]*m;
  b[k] -= b[i]*m;
}
```

Análise: mesmos FLOPs (2n³/3); linha pivô lida 1x a cada 4 linhas → menos volume/miss L2, MFLOP/s sobe (n=1500: 542→386 ms). AVX só sobe com restrict. n pequeno: empate.

### Retrossubstituição: unroll do laço j com acumuladores

```c
for (int i = n-1; i >= 0; --i) {
  x[i] = b[i];
  for (int j = i+1; j < n; ++j) x[i] -= A[i][j]*x[j];
  x[i] /= A[i][i];
}
```

```c
for (int i = n-1; i >= 0; --i) {
  double * restrict Ai = A[i];
  double s0 = 0, s1 = 0, s2 = 0, s3 = 0;
  int j;
  for (j = i+1; j <= n-4; j += 4) {
    s0 += Ai[j]*x[j];     s1 += Ai[j+1]*x[j+1];
    s2 += Ai[j+2]*x[j+2]; s3 += Ai[j+3]*x[j+3];
  }
  for (; j < n; ++j) s0 += Ai[j]*x[j];
  x[i] = (b[i] - (s0+s1+s2+s3)) / Ai[i];
}
```

Análise: U&J em i impossível (x\[i\] depende de x\[j>i\]). Quebra cadeia de dependência da soma → mais FMAs/ciclo; O(n²), ganho pequeno; diferença \~1e-17 é arredondamento.

### MVM: unroll & jam do laço i

```c
for (int i = 0; i < n; ++i)
  for (int j = 0; j < n; ++j) C[i] += A[i][j] * B[j];
```

```c
int i;
for (i = 0; i < n - n%4; i += 4) {
  double * restrict A0 = A[i],   * restrict A1 = A[i+1];
  double * restrict A2 = A[i+2], * restrict A3 = A[i+3];
  double c0 = C[i], c1 = C[i+1], c2 = C[i+2], c3 = C[i+3];
  for (int j = 0; j < n; ++j) {
    double bj = B[j];
    c0 += A0[j]*bj; c1 += A1[j]*bj; c2 += A2[j]*bj; c3 += A3[j]*bj;
  }
  C[i] = c0; C[i+1] = c1; C[i+2] = c2; C[i+3] = c3;
}
for (; i < n; ++i)
  for (int j = 0; j < n; ++j) C[i] += A[i][j] * B[j];
```

Análise: B carregado n/4 vezes em vez de n; memory bound, ganho constante (n=1500: 1,7x). Mesmos 2n² FLOPs; volume L2/L3 cai.

### Gauss-Seidel: tirar if (fissão do intervalo j)

```c
for (int i = 0; i < n; ++i) {
  double s = 0;
  for (int j = 0; j < n; ++j)
    if (i != j) s += A[i][j] * x[j];
  x[i] = (b[i] - s) / A[i][i];
}
```

```c
for (int i = 0; i < n; ++i) {
  double * restrict Ai = A[i];
  double s = 0;
  for (int j = 0; j < i; ++j)   s += Ai[j] * x[j];
  for (int j = i+1; j < n; ++j) s += Ai[j] * x[j];
  x[i] = (b[i] - s) / Ai[i];
}
```

Análise: mesmos FLOPs; sem desvio no laço interno → vetoriza, menos branch miss. U&J em i impossível (usa x\[i\] novo); em Jacobi possível (= MVM).

### LU: unroll & jam do laço k

```c
for (int i = 0; i < n; ++i)
  for (int k = i+1; k < n; ++k) {
    double m = A[k][i] / A[i][i];
    A[k][i] = m;
    for (int j = i+1; j < n; ++j) A[k][j] -= A[i][j] * m;
  }
```

```c
for (int i = 0; i < n; ++i) {
  double * restrict Ai = A[i];
  int k;
  for (k = i+1; k <= n-4; k += 4) {
    double * restrict A0 = A[k],   * restrict A1 = A[k+1];
    double * restrict A2 = A[k+2], * restrict A3 = A[k+3];
    double m0 = A0[i]/Ai[i], m1 = A1[i]/Ai[i], m2 = A2[i]/Ai[i], m3 = A3[i]/Ai[i];
    A0[i] = m0; A1[i] = m1; A2[i] = m2; A3[i] = m3;
    for (int j = i+1; j < n; ++j) {
      double aij = Ai[j];
      A0[j] -= aij*m0; A1[j] -= aij*m1; A2[j] -= aij*m2; A3[j] -= aij*m3;
    }
  }
  for (; k < n; ++k) {
    double m = A[k][i] / Ai[i];
    A[k][i] = m;
    for (int j = i+1; j < n; ++j) A[k][j] -= Ai[j] * m;
  }
}
```

Análise: igual ao Gauss (guarda m em vez de 0). Permutação fora do trecho.

### MMM: troca de laços (ikj)

```c
for (int i = 0; i < n; ++i)
  for (int j = 0; j < n; ++j) {
    C[i][j] = 0.0;
    for (int k = 0; k < n; ++k) C[i][j] += A[i][k] * B[k][j];
  }
```

```c
for (int i = 0; i < n; ++i) {
  double * restrict Ci = C[i];
  for (int j = 0; j < n; ++j) Ci[j] = 0.0;
  for (int k = 0; k < n; ++k) {
    double aik = A[i][k];
    double * restrict Bk = B[k];
    for (int j = 0; j < n; ++j) Ci[j] += aik * Bk[j];
  }
}
```

Análise: B e C acessados por linha → vetoriza; n=1024: 1696→374 ms. Mesmos 2n³ FLOPs, miss ratio cai muito.

### MMM: unroll & jam do laço j (slide 32)

```c
for (int i = 0; i < n; ++i) {
  int j;
  for (j = 0; j < n - n%4; j += 4) {
    double c0 = 0, c1 = 0, c2 = 0, c3 = 0;
    for (int k = 0; k < n; ++k) {
      double aik = A[i][k];
      c0 += aik*B[k][j];   c1 += aik*B[k][j+1];
      c2 += aik*B[k][j+2]; c3 += aik*B[k][j+3];
    }
    C[i][j] = c0; C[i][j+1] = c1; C[i][j+2] = c2; C[i][j+3] = c3;
  }
  for (; j < n; ++j) {
    C[i][j] = 0.0;
    for (int k = 0; k < n; ++k) C[i][j] += A[i][k]*B[k][j];
  }
}
```

Análise: A\[i\]\[k\] reusado 4x, C em registrador; B ainda por coluna → ganho pequeno (n=1024: 1,25x).

### MMM: blocking

```c
#define BK 64
#define MIN(a,b) ((a)<(b)?(a):(b))
for (int i = 0; i < n; ++i)
  for (int j = 0; j < n; ++j) C[i][j] = 0.0;   /* zera FORA dos blocos */
for (int ii = 0; ii < n; ii += BK)
  for (int kk = 0; kk < n; kk += BK)
    for (int jj = 0; jj < n; jj += BK) {
      int iend = MIN(ii+BK,n), kend = MIN(kk+BK,n), jend = MIN(jj+BK,n);
      for (int i = ii; i < iend; ++i) {
        double * restrict Ci = C[i];
        for (int k = kk; k < kend; ++k) {
          double aik = A[i][k];
          double * restrict Bk = B[k];
          for (int j = jj; j < jend; ++j) Ci[j] += aik * Bk[j];
        }
      }
    }
```

Análise: bloco de B fica na cache, carregado n/b vezes; n=1024: 6,3x. 3·b²·8 B deve caber na L1/L2. Slide 35 zera C dentro de kk (errado).

### Transposta: blocking

```c
for (int i = 0; i < n; ++i)
  for (int j = 0; j < n; ++j) A[i][j] = B[j][i];
```

```c
for (int ii = 0; ii < n; ii += BK)
  for (int jj = 0; jj < n; jj += BK) {
    int iend = MIN(ii+BK,n), jend = MIN(jj+BK,n);
    for (int i = ii; i < iend; ++i)
      for (int j = jj; j < jend; ++j) A[i][j] = B[j][i];
  }
```

Análise: zero FLOPs → usar L2/L3/MEM; linha de cache de B usada inteira; n=4096: 3,6x. Escrita sequencial (write-allocate). n potência de 2 = thrashing.

### Fusão: resíduo r = b − Ax + norma

```c
for (int i = 0; i < n; ++i) {
  r[i] = b[i];
  for (int j = 0; j < n; ++j) r[i] -= A[i][j] * x[j];
}
double nr = 0;
for (int i = 0; i < n; ++i) nr += r[i] * r[i];
nr = sqrt(nr);
```

```c
double nr = 0;
for (int i = 0; i < n; ++i) {
  double * restrict Ai = A[i];
  double s = b[i];
  for (int j = 0; j < n; ++j) s -= Ai[j] * x[j];
  r[i] = s;
  nr += s * s;
}
nr = sqrt(nr);
```

Análise: mesmos FLOPs, 1 laço e 1 leitura de r a menos; ganho pequeno (O(n) ao lado de O(n²)). Fusão exige mesmo intervalo e sem dependência para frente.

### Newton / Parte 9: invariante, sem sqrt, fusão

```c
for (int i = 0; i < n; ++i) x[i] = x[i] + delta[i];
double norma = 0;
for (int i = 0; i < n; ++i) norma += delta[i]*delta[i];
if (sqrt(norma) < eps) break;
```

```c
double norma = 0, eps2 = eps*eps;
for (int i = 0; i < n; ++i) {
  x[i] += delta[i];
  norma += delta[i]*delta[i];
}
if (norma < eps2) break;
```

Análise: trecho O(n), ganho pequeno; custo real é o Gauss O(n³) por iteração (usar o U&J acima).

### Jacobi: unroll & jam (m=2) + sem if + troca de ponteiros + 1/diag

```c
for (int i = 0; i < n; ++i) {
  double s = b[i];
  for (int j = 0; j < n; ++j)
    if (j != i) s -= A[i][j] * x[j];
  xn[i] = s / A[i][i];
}
for (int i = 0; i < n; ++i) x[i] = xn[i];
```

```c
/* fora do laço de iterações: inv[i] = 1.0 / A[i][i]; */
int i;
for (i = 0; i < n - n%2; i += 2) {
  double s0 = b[i], s1 = b[i+1];
  for (int j = 0; j < n; ++j) {
    s0 -= A[i][j]   * x[j];
    s1 -= A[i+1][j] * x[j];
  }
  s0 += A[i][i] * x[i];  s1 += A[i+1][i+1] * x[i+1];   /* devolve o termo j==i */
  xn[i] = s0 * inv[i];   xn[i+1] = s1 * inv[i+1];
}
for (; i < n; ++i) {
  double s = b[i];
  for (int j = 0; j < n; ++j) s -= A[i][j] * x[j];
  s += A[i][i] * x[i];
  xn[i] = s * inv[i];
}
double *tmp = x; x = xn; xn = tmp;   /* x e xn: ponteiros (malloc) */
```

### Tridiagonal: matriz cheia → 3 vetores (Thomas, O(n))

```c
for (int i = 0; i < n; ++i)
  for (int k = i+1; k < n; ++k) {
    double m = A[k][i] / A[i][i];
    for (int j = i; j < n; ++j) A[k][j] -= A[i][j] * m;
    b[k] -= b[i] * m;
  }
for (int i = n-1; i >= 0; --i) {
  double s = b[i];
  for (int j = i+1; j < n; ++j) s -= A[i][j] * x[j];
  x[i] = s / A[i][i];
}
```

```c
/* a = sub (a[0] não usado), d = diag, c = super (c[n-1] não usado) */
for (int i = 0; i < n-1; ++i) {
  double m = a[i+1] / d[i];
  d[i+1] -= c[i] * m;
  b[i+1] -= b[i] * m;
}
x[n-1] = b[n-1] / d[n-1];
for (int i = n-2; i >= 0; --i)
  x[i] = (b[i] - c[i] * x[i+1]) / d[i];
```

### MMQ polinomial: montar sistema normal sem pow() + somas Σx^k uma vez

```c
for (int r = 0; r < m; ++r) {
  for (int c = 0; c < m; ++c) {
    A[r][c] = 0;
    for (int i = 0; i < n; ++i) A[r][c] += pow(x[i], r) * pow(x[i], c);
  }
  b[r] = 0;
  for (int i = 0; i < n; ++i) b[r] += y[i] * pow(x[i], r);
}
```

```c
double S[2*M-1] = {0};            /* S[k] = soma x^k, k = 0..2m-2 */
for (int r = 0; r < m; ++r) b[r] = 0;
for (int i = 0; i < n; ++i) {
  double p = 1.0;
  for (int k = 0; k < 2*m-1; ++k) {
    S[k] += p;
    if (k < m) b[k] += y[i] * p;
    p *= x[i];
  }
}
for (int r = 0; r < m; ++r)
  for (int c = 0; c < m; ++c) A[r][c] = S[r+c];
```

### Trapézios: sem if + x = a + i\*h + unroll 4 acumuladores

```c
double s = 0, x = a;
for (int i = 0; i <= n; ++i) {
  if (i == 0 || i == n) s += f(x);
  else                  s += 2*f(x);
  x += h;
}
T = s * h / 2;
```

```c
double s0 = 0, s1 = 0, s2 = 0, s3 = 0;
int i;
for (i = 1; i <= n-1 - (n-1)%4; i += 4) {
  s0 += f(a + i*h);      s1 += f(a + (i+1)*h);
  s2 += f(a + (i+2)*h);  s3 += f(a + (i+3)*h);
}
for (; i < n; ++i) s0 += f(a + i*h);
T = h * (0.5*(f(a) + f(b)) + (s0 + s1) + (s2 + s3));
```

### Simpson 1/3: sem if/% no laço, ímpares e pares separados (n par)

```c
double S = 0;
for (int k = 0; k <= n; ++k) {
  double c = (k == 0 || k == n) ? 1 : ((k % 2) ? 4 : 2);
  S += c * f(a + k*h);
}
S *= h / 3;
```

```c
double si = 0, sp = 0;
for (int k = 1; k < n-1; k += 2) {
  si += f(a + k*h);
  sp += f(a + (k+1)*h);
}
si += f(a + (n-1)*h);
S = h/3 * (f(a) + f(b) + 4*si + 2*sp);
```

### Lagrange: tirar if (j != i) + 1 divisão por termo

```c
double P = 0;
for (int i = 0; i < n; ++i) {
  double L = 1;
  for (int j = 0; j < n; ++j)
    if (j != i) L *= (xa - x[j]) / (x[i] - x[j]);
  P += y[i] * L;
}
```

```c
double P = 0;
for (int i = 0; i < n; ++i) {
  double num = 1, den = 1;
  for (int j = 0;   j < i; ++j) { num *= xa - x[j]; den *= x[i] - x[j]; }
  for (int j = i+1; j < n; ++j) { num *= xa - x[j]; den *= x[i] - x[j]; }
  P += y[i] * num / den;
}
```

### MVM transposta (y = Aᵀx): troca de laços + unroll & jam (m=2)

```c
for (int j = 0; j < n; ++j)
  for (int i = 0; i < n; ++i)
    y[j] += A[i][j] * x[i];      /* acesso por coluna */
```

```c
int i;
for (i = 0; i < n - n%2; i += 2)
  for (int j = 0; j < n; ++j)
    y[j] += A[i][j]*x[i] + A[i+1][j]*x[i+1];
for (; i < n; ++i)
  for (int j = 0; j < n; ++j)
    y[j] += A[i][j]*x[i];
```

Todos testados (gcc -O3): mesmo resultado que o alvo, diferença ≤ 1e-15 (ordem das somas).
