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
5. Excluidas: 13 estaciones nuevas de la ampliacion norte (Andina) y la Linea 2 (solo 5 estaciones operativas,
   sin conexion con el resto; el resto esta en construccion o proyectado).

## Corredores / avenidas (version 2 de la red, agregados el 21 de noviembre de 2026)
Para que la red tenga ciclos y varios puntos de transbordo se modelaron dos ejes de avenidas que cruzan el
Metropolitano y la Linea 1. Son paraderos REPRESENTATIVOS en el cruce de avenidas reales de Lima, no una
lista oficial de paraderos de la ATU:
- Corredor Azul (Plaza San Martin - Garcilaso - Av. Arequipa - Av. Angamos): 8 vertices. Ruta general segun
  El Peruano / ATU; los cruces exactos son aproximados.
- Corredor Rojo (Av. Javier Prado, de Salaverry a Aviacion): 4 vertices.
- Transbordos entre ejes (8, minutos SUPUESTOS por cercania a pie): Central-Grau 6; Jiron de la Union-Plaza San Martin 3;
  Arequipa/Javier Prado azul-rojo 2; Javier Prado rojo-Metropolitano 2; Javier Prado Aviacion-La Cultura 4;
  Arequipa-Canaval y Moreyra-Metropolitano 7; Angamos-Republica-Metropolitano 2; Angamos-Aviacion-Linea 1 2.
- Resultado: 80 vertices, 84 aristas, 5 ciclos independientes. La figura es esquematica, no a escala.
- POR VERIFICAR: cruces exactos y distancias reales de transbordo con el mapa oficial de la ATU / Google Maps.