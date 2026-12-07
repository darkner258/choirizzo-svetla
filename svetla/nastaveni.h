// =====================================================================
//  Výchozí nálady, efekty a skladby
// ---------------------------------------------------------------------
//  Tohle se nahraje do krabičky při prvním spuštění a po tlačítku
//  „Výchozí“ na stránce /upravit. Za provozu se všechno upravuje v UI;
//  aktuální text z krabičky zkopíruješ na /upravit → „Text nastavení“.
//
//  Jeden řádek = jedna položka, pole oddělená svislítkem |
//
//  L|Název|BARVA1|BARVA2
//      nálada (pevné barvy). BARVA1 = světla 1 a 3, BARVA2 = světla 2 a 4.
//  E|Název|typ|krok|přechod|BARVA,BARVA,...
//      efekt. typ: fade (prolínání), chase (střih barev), alt (střídání
//      sudá/lichá, 2 barvy), run (běžící světlo: barva 1 běží, barva 2 je
//      pozadí), rainbow (duha, barvy prázdné), inout (střídání vnitřní 2+3 /
//      vnější 1+4, 2 barvy), pulse (puls na dobu: blikne a dozní, barvy se
//      střídají po krocích), pingpong (světlo běží tam a zpět, barva / pozadí),
//      wave (vlna: prolínání posunuté po světlech, přechod jako u fade),
//      center (ze středu ven: 2+3, pak všechna, pak pozadí; barva / pozadí),
//      fill (zaplňování 1, 1+2, … všechna, pak pozadí; barva / pozadí).
//      Krok a přechod v dobách.
//  S|Název|BPM|Nálada,Nálada=Popisek,Efekt=Popisek,...
//      skladba. Nálady a efekty podle názvu (přesně jako výše), max 8,
//      popisek za = je nepovinný (např. Refrén). BPM 0 = tempo neměnit.
//      Na konec části můžeš dát @prolnout nebo @střih – jak se na ni přejde
//      (Energie=Sloka@střih). Bez toho platí pravidlo: nálady, prolínání
//      a duha se prolnou za 0,7 s, ostatní efekty naskočí okamžitě.
//      #BPM na konci části (Barvy na dobu=Refrén#134) při přepnutí na ni
//      nastaví tempo a stisk bere jako začátek doby. Bez # zůstává tempo.
//      Řádky S patří až za všechny L a E. Max 60 skladeb.
//  P|Název skladby
//      setlist: jedna skladba z repertoáru (řádků S) na řádek, v pořadí,
//      jak se hraje. Řádky P patří až za řádky S. Bez řádků P je setlist
//      prázdný a board ukazuje celý repertoár.
//
//  Skladby a tempa jsou z not na disku Choirizzo/Repertoir (BPM 0 = v notách
//  tempo není). Obsah odpovídá nastavení z krabičky (Text nastavení).
//
//  Barva = RRGGBBWW hex: červená, zelená, modrá, bílá dioda (00–FF).
//  Např. FF000000 červená, 001EFF00 modrá, 000000FF bílá dioda.
// =====================================================================
#pragma once

static const char DEFAULT_CONFIG[] = R"CFG(
L|Navy|001E7800|001E7800
L|Červená|FF000000|FF000000
L|Zlatá|A03C0046|A03C0046
L|Hot pink + modrá|FF00C800|001EFF00
L|Fialová|8C00FF00|8C00FF00
L|Zelená + bílá|00FF2800|000000FF
L|Bílá|000000FF|000000FF
L|Rudá|83110000|83110000
L|Stayin still|FFFFFF00|00C8FF00
E|Pomalý fade|fade|8|4|FF000000,FF5A0000,8C00FF00,001EFF00
E|Barvy na dobu|chase|1|0|FF000000,001EFF00,00FF2800,8C00FF00
E|Střídání|alt|1|0|FF000000,001EFF00
E|Duha|rainbow|16|0|
E|Stayin na dobu|chase|1|0|00C8FF00,000000FF
E|Stayin switch|alt|1|0|000000FF,00C8FF00
E|Stayin smooth|fade|2|1|00C8FF00,000000FF
E|Nový efekt|chase|1|0|FF000000,001EFF00
E|Vnitřní/vnější|inout|1|0|FF00C800,001EFF00
E|Puls|pulse|1|0|FF000000,001EFF00
E|Ping-pong|pingpong|0.5|0|000000FF,001E7800
E|Vlna|wave|8|4|FF000000,8C00FF00,001EFF00
E|Ze středu ven|center|1|0|000000FF,00000000
E|Zaplňování|fill|0.5|0|FF5A0000,00000000
S|Bad|100|Navy=Úvod,Červená=Sloka,Barvy na dobu=Refrén,Střídání=Mezihra,Bílá=Konec
S|Balada o kornetovi a dívce|102|Navy=Úvod,Červená=Sloka,Barvy na dobu=Refrén,Střídání=Mezihra,Bílá=Konec
S|Bohemian Rhapsody|0|Navy=Úvod,Zlatá=Sloka,Pomalý fade=Refrén,Fialová=Mezihra,Bílá=Konec
S|Boty proti lásce|0|Navy=Úvod,Zlatá=Sloka,Pomalý fade=Refrén,Fialová=Mezihra,Bílá=Konec
S|Celtic Dance|108|Zelená + bílá=Úvod,Červená=Sloka,Barvy na dobu=Refrén,Střídání=Mezihra,Bílá=Konec
S|Crabbuckit|184|Navy=Úvod,Červená=Sloka,Barvy na dobu=Refrén,Střídání=Mezihra,Bílá=Konec
S|Flat Foot Floogie|0|Navy=Úvod,Zlatá=Sloka,Pomalý fade=Refrén,Fialová=Mezihra,Bílá=Konec
S|Fly Me to the Moon|115|Navy=Úvod,Červená=Sloka,Barvy na dobu=Refrén,Střídání=Mezihra,Bílá=Konec
S|Human|74|Navy=Úvod,Zlatá=Sloka,Pomalý fade=Refrén,Fialová=Mezihra,Bílá=Konec
S|I Just Called|121|Navy=Úvod,Červená=Sloka,Barvy na dobu=Refrén,Střídání=Mezihra,Bílá=Konec
S|I Want It That Way|95|Navy=Úvod,Zlatá=Sloka,Pomalý fade=Refrén,Fialová=Mezihra,Bílá=Konec
S|Jazz Man|117|Navy=Úvod,Červená=Sloka,Barvy na dobu=Refrén,Střídání=Mezihra,Bílá=Konec
S|Lean On Me|75|Navy=Úvod,Zlatá=Sloka,Pomalý fade=Refrén,Fialová=Mezihra,Bílá=Konec
S|Markétka|106|Navy=Úvod,Červená=Sloka,Barvy na dobu=Refrén,Střídání=Mezihra,Bílá=Konec
S|Mary Did You Know|105|Navy=Úvod,Červená=Sloka,Barvy na dobu=Refrén,Střídání=Mezihra,Bílá=Konec
S|No|96|Navy=Úvod,Zlatá=Sloka,Pomalý fade=Refrén,Fialová=Mezihra,Bílá=Konec
S|Prawy do lewego|171|Navy=Úvod,Červená=Sloka,Barvy na dobu=Refrén,Střídání=Mezihra,Bílá=Konec
S|Rather Be|118|Navy=Úvod,Červená=Sloka,Barvy na dobu=Refrén,Střídání=Mezihra,Bílá=Konec
S|Rosalina|0|Navy=Úvod,Zlatá=Sloka,Pomalý fade=Refrén,Fialová=Mezihra,Bílá=Konec
S|Run to You|0|Navy=Úvod,Zlatá=Sloka,Pomalý fade=Refrén,Fialová=Mezihra,Bílá=Konec
S|Slim Jim|122|Střídání=Mezihra,Bílá=Konec
S|Stayin' Alive|100|Stayin smooth=Sloka,Stayin switch=Refrén,Stayin still=Konec@střih
S|Tepláky|123|Navy=Úvod,Červená=Sloka,Barvy na dobu=Refrén,Střídání=Mezihra,Bílá=Konec
S|Nothing Holding Me Back|120|Navy=Úvod,Červená=Sloka,Barvy na dobu=Refrén,Střídání=Mezihra,Bílá=Konec
S|Under Pressure|114|Navy=Úvod,Červená=Sloka,Barvy na dobu=Refrén,Střídání=Mezihra,Bílá=Konec
S|Vánoce na míru|123|Navy=Úvod,Červená=Sloka,Barvy na dobu=Refrén,Střídání=Mezihra,Bílá=Konec
S|Vánoční medley|60|Navy=Takt 1#60,Zlatá=Takt 36#98,Barvy na dobu=Takt 54#134,Střídání=Takt 73#178,Barvy na dobu=Takt 89#166,Červená=Takt 109 swing#128,Bílá=Takt 143#104
S|What Was I Made For|80|Navy=Úvod,Zlatá=Sloka,Pomalý fade=Refrén,Fialová=Mezihra,Bílá=Konec
S|What You Waiting For|110|Navy=Úvod,Červená=Sloka,Barvy na dobu=Refrén,Střídání=Mezihra,Bílá=Konec
S|You Give Love a Bad Name|120|Navy=Úvod,Červená=Sloka,Barvy na dobu=Refrén,Střídání=Mezihra,Bílá=Konec
)CFG";
