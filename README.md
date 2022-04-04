# Gr404_2020_G10
## Compilation et exécution
Pour l'installation :
```
$ cd ../chemin/
$ git clone https://forge.univ-lyon1.fr/linux-geii/G404/gr404_2020_g10.git
```
***
1. Pour compiler le programme il faut en premier lieu installer GCC : <br>
voici un lien pour installer MINGW32 si vous n'avez pas GCC, cela vous installera en prime G++ et GDB. <br>
<a href="https://winlibs.com/"> winlibs <br> </a>

2. Puis il faudra le mettre en variable PATH (les deux autres s'y mettront aussi automatiquement) :<br>
décompressez MINGW puis mettez le la ou vous voulez. <br>

> En général, si vous êtes sous Windows, on préfère mettre les programmes 64bit dans ```c:/Programmes\ (x86)/``` et les 32bit dans ```c:/Programmes/``` <br>

3. Sous Windows il faudra chercher dans le menu Windows ```modifier les variable d'environement``` <br>
4. puis cliquez sur ```variables d'environement``` <br>
5. puis double-cliquez sur ```Path``` <br>
6. et y ajouter le chemin vers le dossier bin de MINGW. <br>

Pour compiler il suffira enfin de faire :
```
$ cd ../chemin/nom_du_dossier
$ gcc src/*.c -o bin/Prog -I include -L lib -lCodes
```
> ou si vous ne voulez pas garder le terminal occupé durant l'exécution du programme
```
$ gcc src/*.c -o bin/Prog -I include -L lib -lCodes -mwindows
```
***
Pour l'exécution :
```
$ cd ../chemin/nom_du_dossier
$ ./bin/MasterMind
```
