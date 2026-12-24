I 5 000 matchpar blev vinstvärdet 49,995 procent med halv poäng för oavgjort, trots ett poängövertag på 3,68 i snitt. Det är alltså tveksamt om medelpoängen säger särskilt mycket om jämna matcher.

Efter 14 motståndarturer utan synlig bonus eller femtal återstod i snitt 19,2 poäng mot modellens 3. Medianen var 6 och övre kvartilen 52. Med bonus men utan femtal blev 73 procent av sistaturerna poänglösa. En normalfördelning missar dessa mönster.

V2 använder därför observerade frekvenser för återstående poäng efter 13 eller 14 turer, uppdelat efter bonus och femtal. Vid känt utfall används resultatet direkt. Botens två sista turer optimeras med dynamisk programmering mot denna fördelning, med en liten vikt för egen poäng vid likvärdiga beslut. Modellen bortser vid planeringen från hur kommande motståndarpoäng kan påverka nästa beslut. Den räknar om efter ny information. Koden har syntaxkontrollerats. Effekten på nya matchpar är okänd.
