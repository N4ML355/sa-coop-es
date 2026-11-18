Mod para GTA San Andreas 1.0 US con el que la historia se puede pasar entre dos, tres o cuatro jugadores por red.

## Qué hay de nuevo

- **Skins, tecla F4.** La ventana de skins tiene la gente normal del juego por pestañas, 266 skins de packs de otros autores (los nuevos miembros de Families, Ballas, Vagos y Aztecas, las bandas de San Fierro y Las Venturas, motoristas, peatones beta y peatones recortados del juego) y tus skins propios de la carpeta `coop\skins`. El skin puesto lo ven todos los jugadores. Se mantiene tras cargar un guardado y en las cinemáticas: el host hace el papel de CJ con su skin y mueve los labios, y los compañeros están al lado en los suyos. Con un skin tu personaje camina como su persona y habla con su voz.
- **La voz del héroe con skin.** En las cinemáticas y los diálogos de la historia el héroe con skin tiene voz propia, femenina o masculina según el skin, y el nombre de CJ no suena ni en el habla ni en los subtítulos. Las voces van en la carpeta `coop\voices` del archivo, por eso el archivo pesa unos 520 MB. Sin esa carpeta suena la voz de CJ.
- **A bordo sin sitios, tecla G.** En el Shamal y otros aviones sin asientos de pasajero, y en helicópteros y barcos sin sitio libre, la tecla G te sube a bordo con el conductor. En un barco cada uno tiene su asiento, y con la vista del arma el jugador se levanta y dispara. En un avión el primero se sienta junto al piloto. La vista se cambia con la tecla de cambiar cámara.
- **A quién espera la misión.** En el marcador de la misión el host ve los nicks de quienes espera, y la tecla Y empieza la misión enseguida y trae a los rezagados a su lado. Si el compañero se puso en el marcador primero, con Y el host aparece enseguida a su lado.
- **Color del jugador.** El color de la flecha que el jugador elige en la ventana F9 o con `/blip` colorea ahora también su nick en el chat y sobre la cabeza, su marca del mapa y el camino hasta ella en el radar.
- **Mando.** La cruceta responde a la pregunta del centro de la pantalla (`/tp`, una invitación, un reto): derecha como Y, izquierda como N.
- **Códigos de trucos.** El host puede prohibírselos a los compañeros con la casilla de la ventana F9 (#118).
- **Objetos en las animaciones.** Al fumar, beber, comer, hablar por teléfono o hacer una foto CJ lleva en la mano un cigarro, una botella, una lata, una hamburguesa, un teléfono o una cámara, y los demás jugadores lo ven. Cuando escribes en el chat, CJ gesticula un momento.
- **Carreras de César.** Corren todos los que estén junto al host en la salida: cada uno con su coche igual, sus puntos de control y su puesto (#139).
- **Tres o cuatro en un coche.** Si el host no tiene sitio libre, el primer compañero recibe un vehículo propio y los demás suben con él (#137). En «Reuniting the Families» los compañeros tienen su coche detrás del de Sweet: el primero lo conduce, los demás disparan desde él y no se hieren entre sí.
- **Ametralladoras.** Las ráfagas del Hunter, el Sea Sparrow y el Rustler las ven y oyen los otros jugadores.
- **Compatibilidad.** Si SA-MP u open.mp inicia el juego, el mod se apaga solo. Con el mod de vista en primera persona (First Person Mod 3.0 de BoPoH) funcionan también los skins propios.
- **Esquina de la pantalla.** La línea «SA:COOP · host · ping» de la esquina inferior derecha ya no está. El ping de cada jugador se ve en la ventana F2.

## Correcciones

- Si el guardado del host se hizo con otro `data\script\main.scm`, la ventana F9 lo dice en vez de cerrarse de golpe.
- Quitados los cierres al cargar el mundo durante una cinemática, en el conductor de un coche al azar tras la ventana F4, cuando un peatón se sube a un coche borrado, al cerrar el juego con skins propios, en las animaciones de la gente (#116) y con comandos de script dañados (#120).
- Tras «Air Raid» el compañero ya no se queda con la minigun.
- El host ya no oye una minigun sin fin después de que el compañero dispare desde un coche o un barco.
- En las misiones de Zero el avioncito y el helicóptero del compañero se manejan como los del host: gas con W, atrás con S.
- Mientras el host baila en el club, el reloj del compañero ya no salta a medianoche y vuelve.
- Tras comprar la tienda de Zero, Wang Cars o el aeródromo, al compañero se le va enseguida el cartel de venta. No le hace falta comprarlo: el ingreso es común.
- Pay 'n' Spray quita las estrellas también al pasajero del conductor (#135).
- El código de invitación ya no deja de funcionar a los pocos minutos de arrancar el servidor (#133, #138).
- El compañero puede comprar el billete de avión en el aeropuerto (#119).
- El límite diario del gimnasio del compañero ya no viene del mundo del host (#132).
- La novia en la cita la ve también el otro jugador.
- El coche del otro jugador en la sala del taller ya no se ve y no estorba.
- El apuñalamiento por la espalda lo ven los dos jugadores.
- Un compañero con mods de mapa ya no se queda con las barreras de los puentes.
- Tras cargar el mundo del host, el compañero sale de Binco y de las otras tiendas en su ciudad, no en Los Santos.
- En «Life's a Beach» y «555 We Tip» los compañeros salen del garaje cerrado. Si el host va de pasajero y la misión lleva el coche sola, el host se pone al volante.
- Si la misión traslada al host junto con su coche, el coche del compañero ya no aparece justo dentro de él.

## Instalación

Descomprime `SA-COOP.zip` en la carpeta del juego, de modo que `coop.asi`, `install.bat` y la carpeta `coop` queden junto a `gta_sa.exe`, y ejecuta `install.bat`. La guía detallada va en el archivo `Instrucciones.txt` del archivo comprimido, y la descripción del mod en el README del repositorio.

Para actualizar desde la versión anterior, descomprime el archivo sobre los archivos viejos. Los ajustes y el progreso de los compañeros se quedan, y no hace falta ejecutar `install.bat` otra vez. El archivo `coop\packs\fortnite.ifp` de la versión anterior ya no hace falta y se puede borrar.

Las versiones 0.3.3 y 0.3.4 no se conectan entre sí, así que deben actualizar todos los jugadores.

---

**Nota de este fork:** esto es una traducción al español del mod SA:COOP de Karimov-Akbar, con ayuda de IA. El original está en
[su repositorio](https://github.com/Karimov-Akbar/sa-coop); los fallos del mod en sí se reportan allí y los de la traducción, en este fork.
