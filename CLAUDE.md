# Repères pour Claude (rcsh)

Ce fichier est public, comme tout le dépôt : n'y écrire aucun détail interne (noms de machines, adresses, chemins personnels, dépôts privés, secrets).

Shell rc pour scripts portables sous Windows 11 : le `rcsh` de 9pm, corrigé et recompilé avec tcc. Dépôt fonctionnel, publié tel quel, sans support (issues et pull requests non suivies). Corrections, installation et compilation : [README.md](README.md).

## Où sont les choses
- `src/rcsh/` (le shell) et `src/9pm/` (sa bibliothèque, liée dans l'exécutable) : sources de `9pm051031.zip`, licence LPL 1.02 (`LICENSE.txt`, `NOTICE`), avec les corrections listées dans le README (fichier touché indiqué pour chacune).
- `tcc/` et `include/9pm/windows.h` : adaptations à tcc.
- `lib/rcmain` : à installer avec `rcsh.exe` (`C:\9pm\lib\rcmain`).
- `bin/*.rcs` : outils qui manquent à 9pm sous Windows (`mkdir -p`, `du -s`, `sha256sum`, `unzip`, `jq`, `pass`).
- [docs/pieges.md](docs/pieges.md) : pièges de rc, de rcsh et des outils de 9base et 9pm. À lire avant d'écrire ou de corriger un script rc qui doit tourner sous Linux et Windows.

## Construire et vérifier
- Compilation sous Windows seulement : `powershell -ExecutionPolicy Bypass -File compiler.ps1 C:\tcc-dev` (tcc `i386-win32`, `rcsh.exe` 32 bits).
- Essai : `cmd /c "rcsh essai.rc < NUL"` depuis le dossier du dépôt, après avoir sorti `rcsh.exe` de ce dossier (sinon cmd lance celui-là, qui ne trouve pas `rcmain`). Sous Linux, avec le rc de 9base : `./essai.rc rc < /dev/null`.
- Une correction s'accompagne de son point dans `essai.rc` et de sa ligne dans le README.

## À savoir
- Limite connue : un here-document à gauche d'un tube (`cmd <<FIN | autre`) échoue encore.
- Ne pas utiliser le `chmod` de 9pm (voir `docs/pieges.md`).
- `rcsh.exe`, `obj/`, `*.o` restent hors git ; le binaire se publie dans les Releases GitHub, empreinte SHA-256 dans les notes de version, seulement à la demande de l'utilisateur.
