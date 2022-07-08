[Project Omschrijving](Project Omschrijving.md) | [Aandrijving](Aandrijving.md) | [Belasting](Belasting.md)  |  [Home](Home.md)

De boordcomputer van de Testla is het systeem wat alle signalen van de andere subsystemen ontvangt. Tevens is de boordcomputer verantwoordelijk voor het aansturen van zowel de belasting als het aandrijfsysteem. Daarbij is de boordcomputer het systeem waar de gebruiker de meeste interactie mee heeft. 
Naast het beheren en besturen is de boordcomputer verantwoordelijk voor het verwarmen van de testomgeving. Dit wordt gedaan middels een DC/DC converter die een 25 Watt verhittingselement moet kunnen aansturen. 

De gebruiker kan via een simpele interface aangeven of hij de opstelling manueel of geautomatiseerd wil laten opereren. Indien manueel geselecteerd is zal de gebruiker via een draaiknop het toerental moeten kunnen regelen. De belasting moet ingesteld kunnen worden door de gewenste belasting in te voeren. Deze zal voor de rest van de test op deze waarde blijven. Enkel bij stilstand van het systeem kan er een nieuwe waarde worden ingevoerd. 
Bij het selecteren van een geautomatiseerde regeling wordt er door de gebruiker een snelheid profiel en belasting profiel ingeladen. Daarnaast is er een profiel van de temperatuur welke wordt verkregen vanuit de gebruiker, dit is een signaal wat enkel het vermogen aangeeft tussen 0 en 25 Watt. 
Indien er een probleem ontstaat of er een calamiteit is kan de gebruiker een noodknop indrukken welke het systeem in een veilige staat moet brengen. 
Naast de verschillende profielen of modi van het systeem is de gebruiker ook verantwoordelijk voor het initialiseren van het systeem. Zo moet de gebruiker een aantal veiligheidsparameters invoeren zijnde:

•	Maximum stroom aandrijving
•	Maximum spanning aandrijving
•	Maximum vermogen belasting
•	Maximum snelheid 
•	Maximum temperatuur belasting

Het initialisatie proces is van belang om de testopstelling juist klaar te zetten. De klant heeft het volgende voorstel:

1.	Versturen start initialisatie
2.	Versturen maximum waardes en rust stand (0 Watt, 0 r.p.m.) setpoint
3.	Terugkoppeling van systemen dat waardes zijn ontvangen
4.	Terugkoppeling naar gebruiker dat alles klaar is
5.	Start knop van de gebruiker.
6.	Vrijgeven en starten opstelling, vanaf hier worden pas de setpoint waardes verstuurd naar de andere systemen.

De gebruiker ontvang een grafiek van de boordcomputer van de snelheid, het vermogen over de belasting, het vermogen van de aandrijving en het rendement van de aandrijving en de belasting. 
De boordcomputer verdeelt de parameters over de twee subsystemen en ontvangt de benodigde data om de klant van de bovengenoemde gegevens te voorzien. 

De volgende gegevens stuurt de boordcomputer naar het aandrijfsysteem:
•	Snelheid setpoint
•	Start initialisatie
•	Start
•	Max stroom
•	Max spanning

De volgende gegevens ontvangt de boordcomputer van het aandrijfsysteem:
•	Spanning en stroom meet waardes
•	Aandrijving gereed
•	Overload/Overvoltage aandrijving
•	Rendement aandrijving
•	Snelheid

De volgende gegevens stuurt de boordcomputer naar de belasting:
•	Start
•	Start initialisatie
•	Vermogen setpoint
•	Max vermogen
•	Max snelheid
•	Max temperatuur

De volgende gegevens ontvangt de boordcomputer van de belasting:
•	Rendement belasting
•	Belasting gereed
•	Temperatuur
•	Overload belasting
•	Overspeed
•	Overheat
•	Vermogen en koppel belasting motor
<!---![MCU.PNG](https://bitbucket.org/repo/7znBkG9/images/3687572528-MCU.PNG)-->