# Siilo 0.2

## Keyboard

- Original on oletus. Koko koskettimisto soittaa siiloa ja automaattista parvea, kuten versiossa 0.1.
- Split jakaa koskettimiston. Vasemmalla soi siilo, oikealla kuusi itsenäistä pulua. Taustaparvi vaikenee.
- Split + flock säilyttää myös vasemman käden mukana kuuluvan automaattisen parven.

First pigeon MIDI note valitsee oikean käden ensimmäisen sävelen. Oletus on 60 eli keski-C.
Jakoa voi siirtää kesken soinnun. Jo soivat sävelet säilyvät alkuperäisellä puolella vapautukseen asti.
Pulu soi myös yksin. Sen sävelkorkeus seuraa kosketinta pienellä alukkeen liu'ulla.
Pidetty sävel toistaa pitkän ja lyhyen tavun. Kosketusvoimakkuus ohjaa tasoa, CC1
vahvistaa värinää ja pitch bend vaikuttaa molempiin käsiin ±2 puolisävelaskelta.
Pulu ja siilo jakavat betonikaiun. Vanha tallennettu tila avautuu Original-tilassa.

## Siilon ääni

16-ääninen betonisoitin. Kaksi hieman eri vireistä värähtelyä per kosketin.
Sama tuulenpuuska nostaa vihellyksiä ja kasvattaa jyväsateen tiheyttä.
Jyvät herättävät myös soinnun korkeita osasäveliä. Betoniseinien heijastukset
kiertävät kahdessa eripituisessa, toisiinsa kytketyssä viiveessä.

Säätimet järjestyksessä välillä 0–1

- Concrete säätää pohjasointia, Grain jyviä ja Wind tuulen laulua.
- Fill vaimentaa heijastuksia ja vihellystä säiliön täyttyessä.
- Bloom pidentää nousua ja jälkisointia. Conveyor säätää kuljetinta.
- Pigeons ohjaa sekä soitettujen että automaattisten pulujen kujerrusta ja Wings siiveniskuja.
- Echo säätää heijastusten määrää.

Pulut kujertavat eri korkeuksilta omassa tahdissaan. Parvi lähtee lentoon porrastetusti
noin 14 sekunnin kohdalla ja myöhemmin vaihtelevin väliajoin. Tapahtumakello käy
ääniprosessoinnin aikana myös tauoissa. Pidä kosketinta pohjassa, jotta ympäristö kuuluu.
Kaikki äänet ovat synteettisiä, myös pulut. Kyyhkyslakka-oton arvot ovat 0 0 0 .1 .4 0 1 1 .85.

## Kääntäminen

CMake 3.22+, C++20 ja verkkoyhteys JUCE 8.0.6:n hakemiseen.
Windowsissa Visual Studio 2022 ja Desktop development with C++.

    cmake -S . -B build
    cmake --build build --config Release

VST3 ja Standalone löytyvät build/Siilo_artefacts/Release-kansiosta.
Ensiversiossa on JUCE-vakioeditori. Standalone tarvitsee MIDI-syötteen.

## Kuuntelutesti

Riippumaton renderöijä soittaa yhtä sointua 33 sekuntia ja jättää 12 sekuntia hännälle.
Numeeriset argumentit ovat yhdeksän liukusäätimen järjestyksessä.
Vaihtoehtoisesti anna yksi vertailuotoksen nimi. split soittaa molemmat kädet,
solo pelkän oikean käden ja flock molemmat kädet taustaparven kanssa.
Esimerkki Bashissa tai Windowsin cmd:ssä valmiilla render-ohjelmalla.

    g++ -O3 -std=c++20 render.cpp -o render
    ./render | ffmpeg -f f32le -ar 48000 -ac 2 -i - -b:a 320k demo.mp3

Testi tarkistaa hiljaisuuden, äänten kierrätyksen, lähtötason ja lyhyen hännän kolmella näytetaajuudella.

    g++ -O3 -std=c++20 test.cpp -o test-engine
    ./test-engine
