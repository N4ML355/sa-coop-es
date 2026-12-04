Mod para GTA San Andreas 1.0 US con el que la historia se puede pasar entre dos, tres o cuatro jugadores por red.

## Qué hay de nuevo en 0.3.5

- **Voz por distancia.** Con `proximity = 2` en la sección `[voice]` de `coop\coop.ini`, no se oye al compañero a más de 60 metros ni en otro interior (#155). Por defecto, la voz sigue bajando con la distancia.
- **Juego en la misma red.** Bajo el código de invitación, la ventana F9 muestra «En la misma red» con la dirección del host. Un amigo en esa red puede introducirla en lugar del código, también con puerto. La conexión por código encuentra mejor al host en la red local.
- **Códigos de invitación más seguros.** Ahora tienen 20 caracteres e incluyen un secreto. Tras tres contraseñas incorrectas, el servidor bloquea esa dirección durante un minuto. Los logs no incluyen el código ni las direcciones completas de los jugadores.
- **Armas de mods.** Las armas con número superior a 46 ya no desaparecen al cargar un guardado. Los demás las ven y reciben su daño si tienen el mismo mod (#143, #157).
- **Rostros en escenas de misión.** El compañero ve moverse los labios de los personajes que hablan en las escenas sobre el motor del juego.
- **Diálogos sin el nombre de CJ.** Peluqueros, vendedores, novias y miembros de bandas no llaman por su nombre al héroe con skin. Estas frases están en el nuevo `coop\voices\speech.pak`. «Grove Street - Home» suena con la voz del skin.
- **Avión del host en el aire.** El compañero puede subir a bordo de su avión monoplaza en vuelo, como en «Freefall», y baja si una misión lo traslada a un interior.
- **Grúas y cabrestante.** Las partes de la grúa del host se mueven igual para el compañero. Los demás ven el cable y el cabrestante del helicóptero.
- **Dos en moto.** Si el conductor sale despedido, el pasajero también. El pasajero ya no agarra el manillar.
- **Trabajos a dúo.** RS Haul funciona entre dos sin dejar la pantalla negra a quien se une. En Blood Ring, el segundo jugador puede reparar con la llave inglesa y ganar tiempo en los puntos de control.
- **Cuchillo por la espalda.** El compañero puede matar sigilosamente a personajes de las misiones del host, como los guardias de «Madd Dogg's Rhymes».
- **Trenes y cajas.** El tren del compañero se mueve con suavidad. Las cajas de «Catalyst» y «Robbing Uncle Sam» acompañan al tren y a la carretilla.
- **Instalación en modloader.** Si el mod está allí, pide moverlo a la carpeta del juego y cierra el juego para evitar el fallo al cargar.
- **Informes de cierres.** Ante un bloqueo, `coop\crash.log` registra las pilas de todos los hilos. `coop.log` identifica el script CLEO que lee memoria con un puntero nulo.

## Correcciones

- Eliminada la pantalla negra al conectarse por ropa del host ausente en el `player.img` del compañero (#163).
- Corregidos cierres en garajes con coches de mods, al llenarse el pool de scripts, al faltar texturas de ropa y al consultar personajes que ya no existen (#96, #97, #145).
- Las lecturas de punteros nulos de CLEO devuelven 0 y las escrituras se omiten, evitando cierres.
- Menos desconexiones en redes inestables: los paquetes perdidos se reenvían antes.
- Reconectarse tras morir o ser detenido ya no devuelve las armas perdidas (#164).
- El chat ya no pierde letras con mods de alta frecuencia de fotogramas (#167).
- Los sobornos quitan una estrella a todos los ocupantes del coche (#149).
- La cámara del pasajero tiembla menos (#84).
- Sin daño entre compañeros, el fuego de molotov y lanzallamas no incendia al compañero.
- Los enemigos vuelven a atacar al host después de que se levante.
- Al cargar otro guardado, el compañero recibe ese mundo. Sus armas solo retroceden al volver al mismo guardado.
- Los regalos de dinero y armas durante la carga del mundo ya no se pierden.
- Los coches del garaje de los Johnson entregados al compañero vuelven al host si este se marcha.
- No se confunden las puertas superpuestas de la casa de CJ, la mansión de Madd Dogg y otras nueve casas.
- El compañero conserva el jetpack tras un traslado de misión («Green Goo»).
- Desaparece correctamente el icono rojo de propiedades compradas por el host, como el aeródromo.
- En «Home Invasion», el ruido cuenta solo los sonidos del propio jugador.
- En «Are You Going to San Fierro?», la hierba no se quema de inmediato al repetir la misión.
- En la cinemática `FARL_5A`, el compañero no queda dentro del mueble del televisor.
- La espera en el objetivo ignora a compañeros en otro interior. El host ve a quién espera y puede continuar con Y.
- «Vida compartida» cuenta las muertes dentro de vehículos.
- La copia del otro jugador se queda sin aliento al mismo tiempo que él.
- Los objetos creados por el mod no se incluyen en los guardados.
- Salir con MixSets (`SkipShutdown`) guarda el perfil del compañero y detiene el servidor.
- Las ventanas F4 y U muestran el personaje con Proper Shaders y mantienen sus efectos.
- Se usa la misma ruta de guardados que el juego (#144). Funcionan carpetas con caracteres ajenos al idioma del sistema.
- AltGr ya no se interpreta como Ctrl en el chat.
- El micrófono y los auriculares vuelven a funcionar tras desconectarlos y conectarlos.
- Una versión antigua no sobrescribe perfiles guardados por una versión más nueva.

## Instalación

Descomprime `SA-COOP.zip` en la carpeta del juego, de modo que `coop.asi`, `install.bat` y la carpeta `coop` queden junto a `gta_sa.exe`, y ejecuta `install.bat`. El mod debe estar en la carpeta del juego, no en modloader. La guía en español está en `Instrucciones.txt`.

Para actualizar, descomprime el archivo sobre los archivos viejos. Los ajustes y el progreso se conservan y no hace falta ejecutar `install.bat` otra vez.

**Las versiones 0.3.4 y 0.3.5 no se conectan entre sí: deben actualizar todos los jugadores.**

---

**Nota de este fork:** esto es una traducción al español del mod SA:COOP de Karimov-Akbar, con ayuda de IA. Se conserva el autocompletado de comandos del chat. El original está en
[su repositorio](https://github.com/Karimov-Akbar/sa-coop); los fallos del mod en sí se reportan allí y los de la traducción, en este fork.
