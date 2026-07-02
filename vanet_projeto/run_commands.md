source ~/omnetpp-6.0.3/setenv
cd ~/vanet_projeto/simulations
~/veins/bin/veins_launchd -vv -c sumo-gui

cd ~/vanet_projeto/simulations
~/veins/bin/veins_run -u Qtenv \
  -l ~/veins/src/veins \
  -l /home/$USER/vanet_projeto/out/gcc-release/vanet_projeto \
  -n /home/$USER/vanet_projeto/simulations:/home/$USER/vanet_projeto/src:/home/$USER/veins/src \
  omnetpp.ini -c Emergencia