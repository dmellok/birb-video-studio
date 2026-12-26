/* Strings local to the city, in px_lang order. The row order matches bc_place_t. */
static const char *const city_names[BC_RESIDENTS] = { "Pip", "Chip", "Bean", "Velvet", "Skip", "Crumb", "Tilly", "Loaf", "Sandy" };
static const char *const city_places[BC_RESIDENTS][PX_LANGS] = {
    {"Post Office","Correos","La poste","Postamt","Correios","邮局"},
    {"Arcade","Sala de juegos","Salle de jeux","Spielhalle","Salão de jogos","游戏厅"},
    {"Corner Café","Café del barrio","Café du coin","Eckcafé","Café da esquina","街角咖啡馆"},
    {"Hat Shop","Sombrerería","Chapellerie","Hutladen","Chapelaria","帽子店"},
    {"Fishing Pier","Muelle","Ponton","Angelsteg","Cais de pesca","钓鱼码头"},
    {"Fountain Square","Plaza de la fuente","Place du jet","Brunnenplatz","Praça da fonte","喷泉广场"},
    {"Lighthouse","Faro","Phare","Leuchtturm","Farol","灯塔"},
    {"Bakery","Panadería","Boulangerie","Bäckerei","Padaria","面包店"},
    {"Beach","Playa","Plage","Strand","Praia","海滩"}
};
static const char *const city_lines[BC_RESIDENTS][2][PX_LANGS] = {
    {
        {"I have a letter for “the pigeon”. That narrows it down.", "Carta para «la paloma». Eso aclara mucho.", "Une lettre pour « le pigeon ». C'est précis.", "Ein Brief für die Taube. Sehr genau.", "Uma carta para o pombo. Muito específico.", "有封信写给“鸽子”。这下好找了。"},
        {"One stamp for the envelope. One for my collection.", "Un sello para la carta. Otro para mí.", "Un timbre pour la lettre. Un pour moi.", "Eine Marke für den Brief. Eine für mich.", "Um selo para a carta. Outro para mim.", "一枚邮票贴信封，一枚留给我收藏。"}
    }, {
        {"I beat the high score! I think it was mine.", "¡Superé el récord! Creo que era mío.", "Record battu ! Je crois que c'était le mien.", "Neuer Rekord! Der alte war wohl meiner.", "Bati o recorde! Acho que era meu.", "破纪录了！上次好像也是我。"},
        {"One more game. My wings are warmed up now.", "Otra partida. Ya calenté las alas.", "Encore une partie. Mes ailes sont prêtes.", "Noch ein Spiel. Die Flügel sind warm.", "Mais um jogo. Já aqueci as asas.", "再来一局，翅膀刚热好身。"}
    }, {
        {"Your usual? A tiny coffee and a very large crumb?", "¿Lo de siempre? ¿Café corto y miga gigante?", "Comme toujours ? Petit café et grosse miette ?", "Wie immer? Kleiner Kaffee, großer Krümel?", "O costume? Café curto e migalha gigante?", "老样子？小杯咖啡，超大面包屑？"},
        {"I put a little heart in the foam. It came out egg-shaped.", "Dibujé un corazón en la espuma. Parece un huevo.", "Mon coeur en mousse ressemble à un oeuf.", "Das Herz im Schaum sieht aus wie ein Ei.", "O coração na espuma ficou com ar de ovo.", "奶泡上画了颗心，怎么看都像颗蛋。"}
    }, {
        {"A top hat adds three whole pixels to your height.", "Con chistera creces tres píxeles.", "Un haut-de-forme ajoute trois pixels.", "Mit Zylinder bist du drei Pixel größer.", "Uma cartola dá mais três píxeis de altura.", "戴上高帽，整整长高三个像素！"},
        {"The feather is mine. The hat could be yours.", "La pluma es mía. El sombrero puede ser tuyo.", "La plume est à moi. Le chapeau est pour toi.", "Die Feder ist meine. Der Hut wäre was für dich.", "A pena é minha. O chapéu pode ser teu.", "羽毛归我，帽子可以归你。"}
    }, {
        {"Something tugged on my line! Oh. It was my foot.", "¡Ha picado algo! Ah. Era mi pie.", "Ça mord ! Ah, c'est ma patte.", "Es zieht! Ach, das ist mein Fuß.", "Algo puxou a linha! Ah, foi o meu pé.", "有东西拉鱼线！哦，是我的脚。"},
        {"All quiet down here. Even the fish are having a nap.", "Qué paz. Hasta los peces duermen.", "Quel calme. Même les poissons dorment.", "Alles still. Selbst die Fische schlafen.", "Que sossego. Até os peixes dormem.", "这里好安静，连鱼都在午睡。"}
    }, {
        {"I made a wish for breadcrumbs. Look down.", "Pedí migas al pedir un deseo. Mira abajo.", "J'ai fait un voeu de miettes. Regarde par terre.", "Ich habe mir Krümel gewünscht. Schau mal runter.", "Pedi migalhas à fonte. Olha para o chão.", "我许愿要面包屑。往下看。"},
        {"That statue is my great-great-grandbirb. Probably.", "Esa estatua es mi tatarabuelo. Creo.", "La statue, c'est mon ancêtre. Je crois.", "Das ist mein Ururgroßvater. Glaube ich.", "A estátua é o meu antepassado. Acho eu.", "那雕像是我的祖先。大概吧。"}
    }, {
        {"I blink once. The lighthouse blinks twice.", "Parpadeo una vez. El faro, dos.", "Je cligne une fois. Le phare, deux.", "Ich blinzle einmal. Der Turm zweimal.", "Eu pisco uma vez. O farol, duas.", "我眨一次眼，灯塔闪两次。"},
        {"I keep the light on for the paper boats.", "Dejo la luz para los barcos de papel.", "Ma lumière guide les bateaux en papier.", "Mein Licht hilft Papierbooten.", "A luz é para os barcos de papel.", "我给纸船留着灯。"}
    }, {
        {"I baked twelve rolls. Eleven. Ten.", "Hice doce panes. Once. Diez.", "Douze petits pains. Onze. Dix.", "Zwölf Brötchen. Elf. Zehn.", "Doze pãezinhos. Onze. Dez.", "烤了十二个面包。十一个。十个。"},
        {"The crumbs are free. I checked.", "Las migas son gratis. Lo comprobé.", "Les miettes sont gratuites. Promis.", "Krümel sind gratis. Hab gefragt.", "As migalhas são grátis. Eu conferi.", "面包屑免费，我问过了。"}
    }, {
        {"I packed a towel and forgot my feet.", "Traje toalla y olvidé mis patas.", "Ma serviette est là. Mes pattes ?", "Handtuch dabei. Füße vergessen.", "Trouxe a toalha e esqueci os pés.", "带了毛巾，忘了带脚。"},
        {"I can hear the sea in this shell. And outside it.", "Oigo el mar en la concha. Y fuera.", "La mer dans le coquillage. Et dehors.", "Ich höre das Meer. Auch ohne Muschel.", "Ouço o mar na concha. E fora dela.", "贝壳里有海声。外面也有。"}
    }
};
enum { CITY_HINT, CITY_DAY, CITY_NIGHT, CITY_RACK, CITY_TALK, CITY_CLOSE, CITY_WEAR, CITY_OFF, CITY_BARE, CITY_DISTRICT };
static const char *const city_controls[][PX_LANGS] = {
    {"Tap a birb", "Toca un ave", "Touche un oiseau", "Birb antippen", "Toca numa ave", "轻点小鸟"},
    {"Day", "Día", "Jour", "Tag", "Dia", "白天"},
    {"Night", "Noche", "Nuit", "Nacht", "Noite", "夜晚"},
    {"Hats","Gorras","Bonnets","Hüte","Chapéus","帽子"},
    {"Chat again", "Otra vez", "Reparler", "Nochmal", "De novo", "再聊聊"},
    {"Map", "Mapa", "Carte", "Karte", "Mapa", "地图"},
    {"Wear","Usar","Porter","Tragen","Usar","戴上"},
    {"Take off","Quitar","Enlever","Absetzen","Tirar","摘下"},
    {"No hat","Sin gorro","Sans chapeau","Ohne Hut","Sem chapéu","无帽"},
    {"Town Square","Plaza","Place","Marktplatz","Praça","广场"},
    {"High Street","Calle Mayor","Grand-rue","Hauptstr.","Rua Central","大街"},
    {"Waterfront","Ribera","Le port","Am Wasser","Cais","海边"}
};
static const char *city_word(int id) { return city_controls[id][px_lang()]; }

typedef struct {
    const char *name, *species[PX_LANGS], *lines[2][PX_LANGS];
} guest_t;
static const guest_t guests[BC_GUEST_COUNT]={
    {"Inky", {"Crow","Cuervo","Corneille","Krähe","Corvo","乌鸦"}, {
        {"Found a key. Now I need a house.","Tengo llave. Me falta casa.","Une clé ! Reste à trouver la maison.","Schlüssel da. Haus fehlt.","Achei a chave. Falta a casa.","捡到一把钥匙。现在只缺房子。"},
        {"Shiny things find me.","El brillo me sigue.","Tout ce qui brille me suit.","Glitzer findet mich.","O brilho me encontra.","亮晶晶的东西都来找我。"}}},
    {"Bins", {"White ibis","Ibis blanco","Ibis blanc","Weißer Ibis","Íbis branco","白鹮"}, {
        {"Your chips? Our chips.","¿Tus papas? Nuestras papas.","Tes frites ? Nos frites.","Deine Pommes? Unsere Pommes.","Suas batatas? Nossas batatas.","你的薯条？我们的薯条。"},
        {"I booked a bin for two.","Reservé un cubo para dos.","Une poubelle pour deux !","Eine Tonne für zwei, bitte.","Reservei um cesto para dois.","订了一个双人垃圾桶。"}}},
    {"Puff", {"Cockatoo","Cacatúa","Cacatoès","Kakadu","Cacatua","凤头鹦鹉"}, {
        {"I woke up like this.","Me desperté así.","Au réveil, je suis comme ça.","So bin ich aufgewacht.","Acordei assim.","一觉醒来就这样了。"},
        {"My indoor voice? AAAAA.","¿Bajito? ¡AAAAA!","Ma voix douce ? AAAAA !","Meine leise Stimme? AAAAA!","Falar baixo? AAAAA!","小声点？啊啊啊啊！"}}},
    {"Swoop", {"Magpie","Urraca","Pie","Elster","Pega","喜鹊"}, {
        {"The helmet is for meeting cyclists.","El casco es para ver ciclistas.","Le casque, pour voir les vélos.","Der Helm ist für Radlerbesuche.","Capacete para ver ciclistas.","见骑车的人要戴头盔。"},
        {"I also sing. Very early.","También canto. Muy temprano.","Je chante aussi. Très tôt.","Ich singe auch. Sehr früh.","Também canto. Bem cedo.","我还会唱歌。天没亮就唱。"}}},
    {"Pocket", {"Pelican","Pelícano","Pélican","Pelikan","Pelicano","鹈鹕"}, {
        {"This fish is taking the bus.","Este pez viaja en bus.","Ce poisson prend le bus.","Der Fisch fährt Bus.","O peixe vai de ônibus.","这条鱼在坐公交车。"},
        {"Next stop, the sea!","¡Próxima parada, el mar!","Prochain arrêt, la mer !","Nächster Halt, Meer!","Próxima parada, o mar!","下一站，大海！"}}},
    {"Mine", {"Gull","Gaviota","Mouette","Möwe","Gaivota","海鸥"}, {
        {"I bought this chip. Honestly.","Compré esta papa. En serio.","Cette frite, je l’ai payée.","Die Pommes ist gekauft. Echt.","Comprei esta batata. Juro.","这根薯条是我买的。真的。"},
        {"No receipt. Ate that too.","Sin recibo. Me lo comí.","Le ticket ? Mangé aussi.","Den Bon hab ich gegessen.","Comi o recibo também.","小票也吃了。"}}},
    {"Quill", {"Barn owl","Lechuza","Effraie","Schleiereule","Coruja","仓鸮"}, {
        {"Shh. The book is asleep.","Silencio. El libro duerme.","Chut. Le livre dort.","Psst. Das Buch schläft.","Psiu. O livro dorme.","嘘，书睡着了。"},
        {"Just one more chapter.","Solo un capítulo más.","Encore un chapitre.","Nur noch ein Kapitel.","Só mais um capítulo.","再看一章。"}}},
    {"Twig", {"Frogmouth","Podargo","Podarge","Eulenschwalm","Podargo","蛙口夜鹰"}, {
        {"Just a branch. Keep walking.","Soy una rama. Sigue.","Une branche. Circulez.","Nur ein Ast. Weitergehen.","Sou um galho. Pode passar.","只是一根树枝。请继续走。"},
        {"Branches blink sometimes.","Las ramas parpadean.","Les branches clignent des yeux.","Äste blinzeln manchmal.","Galhos também piscam.","树枝偶尔也会眨眼。"}}},
    {"Boo", {"Boobook","Búho","Ninoxe","Buschkauz","Coruja","鹰鸮"}, {
        {"Who? Oh. Me.","¿Quién? Ah. Yo.","Qui ? Ah. Moi.","Wer? Ach. Ich.","Quem? Ah. Eu.","谁？哦，是我。"},
        {"My alarm goes off at sunset.","Mi alarma suena al ocaso.","Mon réveil sonne au coucher du soleil.","Mein Wecker klingelt abends.","Meu alarme toca ao anoitecer.","我的闹钟在日落时响。"}}},
    {"Moth", {"Owlet-nightjar","Egótelo","Égothèle","Höhlenschwalm","Egótelo","裸鼻鸱"}, {
        {"That moth has followed me all night.","Esa polilla me sigue.","Ce papillon me suit partout.","Die Motte folgt mir die ganze Nacht.","A mariposa me segue.","那只飞蛾跟了我一晚上。"},
        {"We are on a first date.","Es nuestra primera cita.","C’est notre premier rendez-vous.","Unser erstes Date.","É o primeiro encontro.","我们第一次约会。"}}},
    {"Pebble", {"Little penguin","Pingüinito","Petit manchot","Zwergpinguin","Pinguim","小蓝企鹅"}, {
        {"I flew here. Underwater.","Vine volando. Bajo el agua.","Je vole sous l’eau.","Ich bin geflogen. Unter Wasser.","Vim voando. Debaixo da água.","我飞来的。在水下飞。"},
        {"The scarf is for fashion.","La bufanda es por moda.","Mon écharpe ? Pour le style.","Der Schal ist nur Mode.","O cachecol é só estilo.","围巾只是为了好看。"}}},
    {"Wick", {"Night heron","Martinete","Bihoreau","Nachtreiher","Socó","夜鹭"}, {
        {"I light the way for lost socks.","Guío calcetines perdidos.","Je guide les chaussettes perdues.","Ich leite verlorene Socken heim.","Guio as meias perdidas.","我给迷路的袜子照路。"},
        {"Only ever one at a time.","Siempre uno cada vez.","Une à la fois.","Immer nur eine.","Uma de cada vez.","每次都只有一只。"}}}
};
