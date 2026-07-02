# VANET - Corredor de Emergência

Simulação de uma rede veicular (VANET) com **SUMO** + **OMNeT++** + **Veins**, onde veículos de emergência (ambulância/polícia) têm prioridade de comunicação na rede sobre os demais veículos, e um RSU abre o semáforo para eles no cruzamento.

## Dependências

- [OMNeT++ 6.0.3](https://omnetpp.org/download/)
- [Veins](https://veins.car2x.org/) (compatível com OMNeT++ 6.0.x)
- [SUMO](https://sumo.dlr.de/docs/Downloads.php) (≥ 1.15)

## Instalação

1. Instale o SUMO e garanta que `sumo`/`sumo-gui` estejam no `PATH`.
2. Instale o OMNeT++ 6.0.3.
3. Instale o Veins.
4. Coloque este projeto em uma pasta (ex.: `~/vanet_projeto`), com os arquivos `mapa.net.xml`, `veiculos.rou.xml` e `sumo-launchd.launch.xml`.
5. Compile o projeto:
   ```bash
   source ~/omnetpp-6.0.3/setenv
   cd ~/vanet_projeto/src
   make
   ```

## Como rodar

Abra dois terminais.

**Terminal 1 – inicia a ponte com o SUMO:**
```bash
source ~/omnetpp-6.0.3/setenv
cd ~/vanet_projeto/simulations
~/veins/bin/veins_launchd -vv -c sumo-gui
```

**Terminal 2 – roda a simulação:**
```bash
source ~/omnetpp-6.0.3/setenv
cd ~/vanet_projeto/simulations
~/veins/bin/veins_run -u Qtenv \
  -l ~/veins/src/veins \
  -l ~/vanet_projeto/out/gcc-release/vanet_projeto \
  -n ~/vanet_projeto/simulations:~/vanet_projeto/src:~/veins/src \
  omnetpp.ini -c Emergencia
```

## Algoritmo: prioridade de rede para veículos de emergência

O serviço se baseia em dar **prioridade de acesso ao canal sem fio** (802.11p) para veículos de emergência, usando o mecanismo EDCA (Enhanced Distributed Channel Access):

1. **Detecção do veículo de emergência**
   Cada veículo verifica seu tipo no SUMO (`vType`). Se for `ambulancia` ou `policia`, ele é marcado como veículo de emergência e pintado de vermelho.

2. **Envio com prioridade máxima**
   - Veículos de emergência enviam mensagens `"emergency"` a cada **0.5s**, com `UserPriority = 7` → categoria **AC_VO (Voice)**, a de maior prioridade no 802.11p.
   - Veículos comuns enviam apenas `"beacon"` a cada 1s, com `UserPriority = 3` → categoria mais baixa (AC_BE).
   - Como o AC_VO tem `AIFSN` e `CWmin` menores, o veículo de emergência **acessa o canal antes** dos demais sempre que há disputa, garantindo menor atraso na entrega do alerta.

3. **Reação dos veículos comuns**
   Ao receber uma mensagem `"emergency"`, o veículo comum para (velocidade zero), fica laranja por 5 segundos (dando passagem) e depois retoma a velocidade normal.

4. **Reação da RSU / semáforo**
   A RSU do cruzamento, ao receber o alerta, abre a fase verde na direção do veículo de emergência (via TraCI, alterando o estado do semáforo no SUMO) e mantém esse corredor por 15 segundos, restaurando o estado normal em seguida.

Resumindo: a prioridade acontece em duas camadas — **na rede** (acesso ao canal via EDCA/AC_VO) e **no trânsito** (semáforo aberto pela RSU + veículos comuns parando para dar passagem).
