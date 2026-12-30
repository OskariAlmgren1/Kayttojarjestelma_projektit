Projekti 3: Unix Shell

Projektin tavoitteena yksinkertaisuudessaan oli tehdä komentotulkki, jonka nimi on wish. Komentotulkki tarkoittaa ohjelmaa, joka lukee käyttäjän komennon ja käynnistää pyydetyn ohjelman. Tämän jälkeen se odottaa, että ohjelma päättyy, ja lukee vasta sitten seuraavan komennon. Ohjelma käännetään komennolla make, ja sitä voi käyttää kahdella eri tavalla. Ensimmäisenä on komento ./wish, jossa käyttäjä kirjoittaa komennot itse kehotteeseen wish>. Toisena on komento ./wish batch.txt, jossa komennot luetaan tiedostosta eikä kehotetta tällöin näytetä. Ohjelma päättyy komennolla exit, näppäimillä Ctrl+D tai siinä kohtaa, kun tiedosto loppuu.

Ohjelman toiminta perustuu siihen, että jokainen komento käydään läpi samassa järjestyksessä. Kun käyttäjä kirjoittaa esimerkiksi komennon ls -la /tmp, jakaa wish rivin ensimmäisenä sanoihin. Ensimmäinen sana on ohjelman nimi, ja loput ovat sen argumentteja. Tämän jälkeen wish etsii ohjelmaa hakupolun kansioista, joita on alussa vain yksi eli /bin. Kun ohjelma löytyy, luo fork uuden prosessin eli lapsiprosessin. Tämä lapsiprosessi muuttuu execv-kutsun avulla käynnistettäväksi ohjelmaksi, ja wish jää odottamaan sen päättymistä wait-kutsulla. Tärkeänä huomiona on, että execv korvaa aina sen prosessin, joka sitä kutsuu. Jos fork-kutsua ei olisi, häviäisi wish siis itse.

Kolme komentoa wish suorittaa itse. Nämä ovat exit, joka lopettaa ohjelman, cd, joka vaihtaa kansiota, sekä path, joka asettaa uuden hakupolun. Ne eivät voi olla erillisiä ohjelmia. Tämä sen takia, että niiden pitää muuttaa komentotulkkia itseään.

Ohjelman tulosteen voi myös ohjata tiedostoon merkin > avulla. Esimerkiksi ls -la /tmp > output kirjoittaa sekä tulosteen että virheilmoitukset tiedostoon output. Merkki & taas tarkoittaa sitä, että monta ohjelmaa käynnistetään yhtä aikaa. Tässä tapauksessa wish käynnistää ensin kaikki ohjelmat ja odottaa niitä vasta tämän jälkeen.

Jos komennossa on virhe, tulostaa wish ilmoituksen, jonka alku on aina sama ja jonka loppuosa kertoo, mikä meni väärin. Esimerkiksi tuntemattomasta komennosta tulee ilmoitus An error has occurred: command not found. Useimmiten wish jatkaa virheen jälkeen seuraavaan komentoon. Jos argumentteja on kuitenkin liikaa tai komentotiedostoa ei voi avata, päättyy ohjelma paluuarvoon 1.

Argumentteja ja välilyöntejä voi olla kuinka paljon tahansa, ja tyhjät rivit ohitetaan. Huomiona on myös se, että polkuja, esimerkiksi /bin/ls, ei tueta, koska tehtävänannon mukaan niitä ei tarvita. Ohjelmaa testattiin tavallisilla komennoilla, virhetilanteilla sekä suurilla syötteillä. Tämän lisäksi ohjelma läpäisi kurssikirjan 22 valmista testiä, joissa virheilmoituksista verrattiin vain alkuosaa.

Viimeisenä nostan sen, miksi ohjelman käynnistäminen on jaettu kahteen kutsuun. fork- ja execv-kutsujen välissä wish voi vielä muuttaa lapsiprosessin asetuksia, jonka vuoksi tuloste voidaan ohjata tiedostoon ilman, että käynnistettävään ohjelmaan tarvitsee koskea.
