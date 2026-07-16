Repository interfaces zijn voor de communicatie tussen de database en onze model structs

Het idee is dat het voor de rest van onze code niet uitmaakt hoe onze database eruit ziet, die kan gewoon met de interfaces praten
en de specifieke implementatie (in ons geval JSON) zorgt voor de rest

Ik heb alvast JSONRepository classes aangemaakt die overriden van deze interfaces, maar de implementatie moet nog gemaakt worden 