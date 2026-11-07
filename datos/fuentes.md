# Fuentes y supuestos de la red (consultadas el 6 de noviembre de 2026)

## Estaciones (datos tomados de fuentes publicas)
- Metropolitano (42 estaciones, de Matellini a Los Incas): La Republica (27 dic. 2023),
  "Nuevos mapas del Metropolitano: rutas, horarios, mapas y estaciones, segun la ATU".
  https://larepublica.pe/sociedad/2023/12/27/nuevos-mapas-del-metropolitano-rutas-horarios-mapas-y-estaciones-segun-la-atu-rutas-del-metropolitano-paraderos-horarios-recorridos-mapa-qr-metropolitano-749466
- Ramal del centro (Colmena, Jiron de la Union, Tacna, Ramon Castilla): metrolima.info, "Ruta C Metropolitano".
  https://metrolima.info/metropolitano/ruta-c/
- Linea 1 (26 estaciones, de Villa El Salvador a Bayovar): OpenStreetMap Wiki, "Metro de Lima".
  https://wiki.openstreetmap.org/wiki/Metro_de_Lima  (UrbanRail.net confirma 26 estaciones)
- Tiempo del troncal completo (referencia): Peru Gestiona, "Metropolitano Lima 2026".
  https://perugestiona.pe/transporte/metropolitano-lima/  (Naranjal-Matellini: ~90 min regular)

## Supuestos propios (declarar en el informe)
1. Tiempos entre estaciones ESTIMADOS: no encontramos tiempos oficiales por tramo. Se generan de 1 a 3 min
   (media ~2 min) con semilla fija 2026 (generar_red.py). Troncal completo ~ 80 min, cerca del dato de referencia.
2. Transbordo Central (Metropolitano) <-> Grau (Linea 1) de 6 min: SUPUESTO por cercania; no verificado.
3. El ramal Central -> Colmena -> Jiron de la Union -> Tacna -> Ramon Castilla se modela como rama del troncal;
   verificar contra el mapa oficial de la ATU. Un listado consultado lo muestra en secuencia lineal.
4. Se omiten tildes en los nombres para evitar problemas de codificacion en la consola.
5. Excluidas: 13 estaciones nuevas de la ampliacion norte (Andina) y los corredores complementarios.