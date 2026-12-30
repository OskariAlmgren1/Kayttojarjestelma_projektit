Projekti 1: reverse

Projektin tavoitteena oli yksinkertaisuudessaan tehdä ohjelma, joka lukee rivit ja tulostaa ne käänteisessä järjestyksessä eli viimeisen rivin ensimmäisenä. Ohjelma käännetään komennolla make, ja tämän jälkeen sitä voi käyttää kolmella eri tavalla. Ensimmäisenä on komento ./reverse, joka lukee rivit näppäimistöltä ja tulostaa ne näytölle. Toisena on ./reverse input.txt, joka lukee rivit tiedostosta. Viimeisenä on ./reverse input.txt output.txt, jossa tulos kirjoitetaan näytön sijasta toiseen tiedostoon.

Ohjelman toiminta perustuu linkitettyyn listaan, koska rivien määrää ei tiedetä etukäteen. Ohjelma lukee rivit yksi kerrallaan getline-funktiolla ja lisää uuden rivin aina listan alkuun. Jos rivit ovat esimerkiksi hello, this ja is, on lista lopuksi järjestyksessä is, this, hello. Lista on siis valmiiksi käänteisessä järjestyksessä, jonka vuoksi se pitää vain tulostaa alusta loppuun. Tämän jälkeen ohjelma vapauttaa vielä listan käyttämän muistin.

Tehtävänannossa mainittiin, että rivien ja tiedostojen pituutta ei saa olettaa. Rivi voi olla kuinka pitkä tahansa, koska getline kasvattaa puskuria tarvittaessa. Sama koskee myös tiedostoa, koska lista kasvaa rivi kerrallaan ja täten vain tietokoneen muisti rajoittaa kokoa. Tärkeänä huomiona on myös se, että viimeiseltä riviltä voi puuttua rivinvaihto. Tämän takia ohjelma poistaa rivinvaihdot lukiessaan ja lisää ne takaisin tulostaessaan, jotta rivit eivät mene yhteen.

Ohjelma varautuu myös virheisiin. Kun virhe tapahtuu, ohjelma tulostaa ilmoituksen virtaan stderr ja päättyy paluuarvoon 1. Jos argumentteja on liikaa, on ilmoitus usage: reverse <input> <output>. Jos taas tiedostoa ei voi avata, ohjelma kertoo tiedoston nimen, esimerkiksi error: cannot open file 'input.txt'. Tilanteessa, jossa muistin varaaminen epäonnistuu, ilmoitus on malloc failed.

Erikseen nostan vielä tilanteen, jossa syöte- ja tulostiedosto ovat sama tiedosto. Tätä ei sallita, jonka vuoksi ohjelma ilmoittaa Input and output file must differ. Huomiona tähän on se, että pelkkä nimien vertailu ei riitä, koska esimerkiksi input.txt ja ./input.txt ovat sama tiedosto. Tämän vuoksi ohjelma vertaa myös tiedostojen inode-numeroita. Tarkistus tehdään ennen kuin tulostiedosto avataan, koska avaaminen tyhjentäisi tiedoston. Tehtävänannon virheiden lisäksi ohjelma ilmoittaa error: cannot read input, jos syötteen lukeminen epäonnistuu. Tämä sen takia, ettei ohjelma tulosta vajaata tulosta ilman varoitusta.

Ohjelmaa testattiin tavallisilla syötteillä, virhetilanteilla sekä isoilla tiedostoilla. Tämän lisäksi kokeiltiin tyhjää tiedostoa, tyhjiä rivejä sekä linkkejä, jotka osoittavat samaan tiedostoon.

Kokonaisuudessaan linkitetty lista piti ohjelman yksinkertaisena, koska rivejä ei tarvitse kääntää erikseen. Sama ratkaisu toimii sekä lyhyillä että hyvin pitkillä tiedostoilla.
