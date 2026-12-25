// Runtime language selection; all text is UTF-8. ASCII transliteration is used
// only when the host font demonstrably lacks the required glyphs.
#pragma once
#include "priyom_qth.h"
static int priyom_language=0;
static bool priyom_ascii_font=false;
static constexpr const char* priyom_language_ids[]={"en","ru","uk","de","es","pl"};
static constexpr const char* priyom_language_flags[]={"GB","RU","UA","DE","ES","PL"};
static constexpr const char* priyom_language_names[]={"English","Русский","Українська","Deutsch","Español","Polski"};
static constexpr const char* priyom_language_ascii[]={"English","Russkiy","Ukrayinska","Deutsch","Espanol","Polski"};
static int priyom_language_index(const char*id){for(int i=0;i<6;i++)if(priyom::qth::equals(id,priyom_language_ids[i]))return i;return -1;}
static int priyom_system_language(unsigned id){switch(id&0x3ff){case 0x19:return 1;case 0x22:return 2;case 7:return 3;case 10:return 4;case 0x15:return 5;default:return 0;}}
struct PriyomText{const char* native[6];const char* ascii[6];};
static const char* priyom_text(const PriyomText& t){return priyom_ascii_font?t.ascii[priyom_language]:t.native[priyom_language];}
static constexpr PriyomText priyom_refresh={{"Refresh","Обновить","Оновити","Aktualisieren","Actualizar","Odśwież"},{"Refresh","Obnovit","Onoviti","Aktualisieren","Actualizar","Odswiez"}};
#define PRIYOM_REFRESH (priyom_text(priyom_refresh))
static constexpr PriyomText priyom_no_update={{"No successful update from priyom.org","Нет успешного обновления с priyom.org","Немає успішного оновлення з priyom.org","Keine erfolgreiche Aktualisierung von priyom.org","Sin actualización correcta de priyom.org","Brak udanej aktualizacji z priyom.org"},{"No successful update from priyom.org","Net uspeshnogo obnovleniya s priyom.org","Nemaye uspishnogo onovlennya z priyom.org","Keine erfolgreiche Aktualisierung von priyom.org","Sin actualizacion correcta de priyom.org","Brak udanej aktualizacji z priyom.org"}};
#define PRIYOM_NO_UPDATE (priyom_text(priyom_no_update))
static constexpr PriyomText priyom_last_update={{"Last update from priyom.org:\n","Последнее обновление priyom.org:\n","Останнє оновлення priyom.org:\n","Letzte Aktualisierung von priyom.org:\n","Última actualización de priyom.org:\n","Ostatnia aktualizacja z priyom.org:\n"},{"Last update from priyom.org:\n","Poslednee obnovlenie priyom.org:\n","Ostannye onovlennya priyom.org:\n","Letzte Aktualisierung von priyom.org:\n","Ultima actualizacion de priyom.org:\n","Ostatnia aktualizacja z priyom.org:\n"}};
#define PRIYOM_LAST_UPDATE (priyom_text(priyom_last_update))
static constexpr PriyomText priyom_last_failed={{"\nLast fetch attempt failed","\nОшибка последней загрузки","\nПомилка останнього завантаження","\nLetzter Abruf fehlgeschlagen","\nFalló la última descarga","\nOstatnia próba pobrania nieudana"},{"\nLast fetch attempt failed","\nOshibka posledney zagruzki","\nPomilka ostannogo zavantazhennya","\nLetzter Abruf fehlgeschlagen","\nFallo la ultima descarga","\nOstatnia proba pobrania nieudana"}};
#define PRIYOM_LAST_FAILED (priyom_text(priyom_last_failed))
static constexpr PriyomText priyom_auto_tune={{"Automatic tuning","Автонастройка","Автоналаштування","Automatische Abstimmung","Sintonización automática","Automatyczne strojenie"},{"Automatic tuning","Avtonastroyka","Avtonalashtuvannya","Automatische Abstimmung","Sintonizacion automatica","Automatyczne strojenie"}};
#define PRIYOM_AUTO_TUNE (priyom_text(priyom_auto_tune))
static constexpr PriyomText priyom_tooltip_master={{"Master automatic tuning switch.\nIndividual selections are preserved.","Общий переключатель автонастройки.\nВыбор отдельных передач сохраняется.","Загальний перемикач автоналаштування.\nВибрані передачі зберігаються.","Hauptschalter der automatischen Abstimmung.\nEinzelauswahl bleibt erhalten.","Interruptor global de sintonización automática.\nConserva las selecciones individuales.","Główny przełącznik automatycznego strojenia.\nZaznaczone emisje pozostają zapisane."},{"Master automatic tuning switch.\nIndividual selections are preserved.","Obshchiy pereklyuchatel avtonastroyki.\nVybor otdelnykh peredach sokhranyaetsya.","Zagalniy peremikach avtonalashtuvannya.\nVibrani peredachi zberigayutsya.","Hauptschalter der automatischen Abstimmung.\nEinzelauswahl bleibt erhalten.","Interruptor global de sintonizacion automatica.\nConserva las selecciones individuales.","Glowny przelacznik automatycznego strojenia.\nZaznaczone emisje pozostaja zapisane."}};
#define PRIYOM_TOOLTIP_MASTER (priyom_text(priyom_tooltip_master))
static constexpr PriyomText priyom_tooltip_clock={{"%s\nClick to open Priyom.org schedule","%s\nОткрыть расписание Priyom.org","%s\nВідкрити розклад Priyom.org","%s\nZeitplan von Priyom.org öffnen","%s\nAbrir horario de Priyom.org","%s\nOtwórz harmonogram Priyom.org"},{"%s\nClick to open Priyom.org schedule","%s\nOtkryt raspisanie Priyom.org","%s\nVidkriti rozklad Priyom.org","%s\nZeitplan von Priyom.org offnen","%s\nAbrir horario de Priyom.org","%s\nOtworz harmonogram Priyom.org"}};
#define PRIYOM_TOOLTIP_CLOCK (priyom_text(priyom_tooltip_clock))
static constexpr PriyomText priyom_search_hint={{"Search: M12, CW, 10446kHz, Poland, 16:30-17:00 (UTC)","Поиск: M12, CW, 10446kHz, Польша, 16:30-17:00 (UTC)","Пошук: M12, CW, 10446kHz, Польща, 16:30-17:00 (UTC)","Suche: M12, CW, 10446kHz, Polen, 16:30-17:00 (UTC)","Buscar: M12, CW, 10446kHz, Polonia, 16:30-17:00 (UTC)","Szukaj: M12, CW, 10446kHz, Polska, 16:30-17:00 (UTC)"},{"Search: M12, CW, 10446kHz, Poland, 16:30-17:00 (UTC)","Poisk: M12, CW, 10446kHz, Polsha, 16:30-17:00 (UTC)","Poshuk: M12, CW, 10446kHz, Polshcha, 16:30-17:00 (UTC)","Suche: M12, CW, 10446kHz, Polen, 16:30-17:00 (UTC)","Buscar: M12, CW, 10446kHz, Polonia, 16:30-17:00 (UTC)","Szukaj: M12, CW, 10446kHz, Polska, 16:30-17:00 (UTC)"}};
#define PRIYOM_SEARCH_HINT (priyom_text(priyom_search_hint))
static constexpr PriyomText priyom_hide_window={{"Hide window","Скрыть окно","Сховати вікно","Fenster ausblenden","Ocultar ventana","Ukryj okno"},{"Hide window","Skryt okno","Skhovati vikno","Fenster ausblenden","Ocultar ventana","Ukryj okno"}};
#define PRIYOM_HIDE_WINDOW (priyom_text(priyom_hide_window))
static constexpr PriyomText priyom_show_window={{"Show window","Показать окно","Показати вікно","Fenster anzeigen","Mostrar ventana","Pokaż okno"},{"Show window","Pokazat okno","Pokazati vikno","Fenster anzeigen","Mostrar ventana","Pokaz okno"}};
#define PRIYOM_SHOW_WINDOW (priyom_text(priyom_show_window))
static constexpr PriyomText priyom_tooltip_auto={{"Automatically tune selected transmissions","Автонастройка выбранных передач","Автоналаштування вибраних передач","Ausgewählte Sendungen automatisch abstimmen","Sintonizar emisiones seleccionadas automáticamente","Automatyczne strojenie zaznaczonych emisji"},{"Automatically tune selected transmissions","Avtonastroyka vybrannykh peredach","Avtonalashtuvannya vibranikh peredach","Ausgewahlte Sendungen automatisch abstimmen","Sintonizar emisiones seleccionadas automaticamente","Automatyczne strojenie zaznaczonych emisji"}};
#define PRIYOM_TOOLTIP_AUTO (priyom_text(priyom_tooltip_auto))
static constexpr PriyomText priyom_header_station={{"Station","Станция","Станція","Station","Estación","Stacja"},{"Station","Stantsiya","Stantsiya","Station","Estacion","Stacja"}};
#define PRIYOM_HEADER_STATION (priyom_text(priyom_header_station))
static constexpr PriyomText priyom_header_freq={{"kHz / mode","кГц / режим","кГц / режим","kHz / Modus","kHz / modo","kHz / tryb"},{"kHz / mode","kGts / rezhim","kGts / rezhim","kHz / Modus","kHz / modo","kHz / tryb"}};
#define PRIYOM_HEADER_FREQ (priyom_text(priyom_header_freq))
static constexpr PriyomText priyom_header_countdown={{"Starts in","Старт через","Початок через","Start in","Inicio en","Start za"},{"Starts in","Start cherez","Pochatok cherez","Start in","Inicio en","Start za"}};
#define PRIYOM_HEADER_COUNTDOWN (priyom_text(priyom_header_countdown))
static constexpr PriyomText priyom_tooltip_qth={{"Country per Priyom.org: %s (not necessarily transmitter site)","Страна по Priyom.org: %s (не обязательно место передатчика)","Країна за Priyom.org: %s (не обов'язково місце передавача)","Land laut Priyom.org: %s (nicht unbedingt Senderstandort)","País según Priyom.org: %s (no necesariamente ubicación del transmisor)","Kraj wg Priyom.org: %s (niekoniecznie lokalizacja nadajnika)"},{"Country per Priyom.org: %s (not necessarily transmitter site)","Strana po Priyom.org: %s (ne obyazatelno mesto peredatchika)","Krayina za Priyom.org: %s (ne obov'yazkovo mistse peredavacha)","Land laut Priyom.org: %s (nicht unbedingt Senderstandort)","Pais segun Priyom.org: %s (no necesariamente ubicacion del transmisor)","Kraj wg Priyom.org: %s (niekoniecznie lokalizacja nadajnika)"}};
#define PRIYOM_TOOLTIP_QTH (priyom_text(priyom_tooltip_qth))
static constexpr PriyomText priyom_tooltip_qth_missing={{"QTH unknown or not yet fetched","QTH неизвестно или ещё не загружено","QTH невідоме або ще не завантажене","QTH unbekannt oder noch nicht geladen","QTH desconocido o aún no descargado","Brak danych QTH lub jeszcze nie pobrano"},{"QTH unknown or not yet fetched","QTH neizvestno ili eshchyo ne zagruzheno","QTH nevidome abo shche ne zavantazhene","QTH unbekannt oder noch nicht geladen","QTH desconocido o aun no descargado","Brak danych QTH lub jeszcze nie pobrano"}};
#define PRIYOM_TOOLTIP_QTH_MISSING (priyom_text(priyom_tooltip_qth_missing))
static constexpr PriyomText priyom_tooltip_schedule={{"Station %s schedule at Priyom.org","Расписание станции %s на Priyom.org","Розклад станції %s на Priyom.org","Zeitplan der Station %s auf Priyom.org","Horario de la estación %s en Priyom.org","Harmonogram stacji %s na Priyom.org"},{"Station %s schedule at Priyom.org","Raspisanie stantsii %s na Priyom.org","Rozklad stantsiyi %s na Priyom.org","Zeitplan der Station %s auf Priyom.org","Horario de la estacion %s en Priyom.org","Harmonogram stacji %s na Priyom.org"}};
#define PRIYOM_TOOLTIP_SCHEDULE (priyom_text(priyom_tooltip_schedule))
static constexpr PriyomText priyom_tooltip_countdown={{"Countdown to transmission start (UTC)","До начала передачи (UTC)","До початку передачі (UTC)","Countdown bis Sendebeginn (UTC)","Cuenta atrás hasta el inicio (UTC)","Odliczanie do początku emisji (UTC)"},{"Countdown to transmission start (UTC)","Do nachala peredachi (UTC)","Do pochatku peredachi (UTC)","Countdown bis Sendebeginn (UTC)","Cuenta atras hasta el inicio (UTC)","Odliczanie do poczatku emisji (UTC)"}};
#define PRIYOM_TOOLTIP_COUNTDOWN (priyom_text(priyom_tooltip_countdown))
static constexpr PriyomText priyom_window_title={{"Priyom - UTC schedule","Priyom - Расписание UTC","Priyom - Розклад UTC","Priyom - UTC-Zeitplan","Priyom - Horario UTC","Priyom - Harmonogram UTC"},{"Priyom - UTC schedule","Priyom - Raspisanie UTC","Priyom - Rozklad UTC","Priyom - UTC-Zeitplan","Priyom - Horario UTC","Priyom - Harmonogram UTC"}};
#define PRIYOM_WINDOW_TITLE (priyom_text(priyom_window_title))
static constexpr PriyomText priyom_tooltip_opacity={{"Window opacity","Прозрачность окна","Прозорість вікна","Fensterdeckkraft","Opacidad de ventana","Przezroczystość okna"},{"Window opacity","Prozrachnost okna","Prozorist vikna","Fensterdeckkraft","Opacidad de ventana","Przezroczystosc okna"}};
#define PRIYOM_TOOLTIP_OPACITY (priyom_text(priyom_tooltip_opacity))
static constexpr PriyomText priyom_language_label={{"Language","Язык","Мова","Sprache","Idioma","Język"},{"Language","Yazyk","Mova","Sprache","Idioma","Jezyk"}};
#define PRIYOM_LANGUAGE (priyom_text(priyom_language_label))
static constexpr PriyomText priyom_scan={{"Search","Поиск","Пошук","Suche","Buscar","Szukaj"},{"Search","Poisk","Poshuk","Suche","Buscar","Szukaj"}};
#define PRIYOM_SCAN (priyom_text(priyom_scan))
static constexpr PriyomText priyom_local_time={{"Local system time","Местное системное время","Місцевий системний час","Lokale Systemzeit","Hora local del sistema","Czas lokalny systemu"},{"Local system time","Mestnoe sistemnoe vremya","Mistseviy sistemniy chas","Lokale Systemzeit","Hora local del sistema","Czas lokalny systemu"}};
#define PRIYOM_LOCAL_TIME (priyom_text(priyom_local_time))
struct PriyomCountry{const char*iso;PriyomText names;};
static constexpr PriyomCountry priyom_country_names[]={
{"PL",{{"Poland","Польша","Польща","Polen","Polonia","Polska"},{"Poland","Polsha","Polshcha","Polen","Polonia","Polska"}}},
{"RU",{{"Russia","Россия","Росія","Russland","Rusia","Rosja"},{"Russia","Rossiya","Rosiya","Russland","Rusia","Rosja"}}},
{"UA",{{"Ukraine","Украина","Україна","Ukraine","Ucrania","Ukraina"},{"Ukraine","Ukraina","Ukrayina","Ukraine","Ucrania","Ukraina"}}},
{"US",{{"United States","США","США","Vereinigte Staaten","Estados Unidos","Stany Zjednoczone"},{"United States","SShA","SShA","Vereinigte Staaten","Estados Unidos","Stany Zjednoczone"}}},
{"GB",{{"United Kingdom","Великобритания","Велика Британія","Vereinigtes Königreich","Reino Unido","Wielka Brytania"},{"United Kingdom","Velikobritaniya","Velika Britaniya","Vereinigtes Konigreich","Reino Unido","Wielka Brytania"}}},
{"CZ",{{"Czechia","Чехия","Чехія","Tschechien","Chequia","Czechy"},{"Czechia","Chekhiya","Chekhiya","Tschechien","Chequia","Czechy"}}},
{"DE",{{"Germany","Германия","Німеччина","Deutschland","Alemania","Niemcy"},{"Germany","Germaniya","Nimechchina","Deutschland","Alemania","Niemcy"}}},
{"AT",{{"Austria","Австрия","Австрія","Österreich","Austria","Austria"},{"Austria","Avstriya","Avstriya","Osterreich","Austria","Austria"}}},
{"RO",{{"Romania","Румыния","Румунія","Rumänien","Rumanía","Rumunia"},{"Romania","Rumyniya","Rumuniya","Rumanien","Rumania","Rumunia"}}},
{"TW",{{"Taiwan","Тайвань","Тайвань","Taiwan","Taiwán","Tajwan"},{"Taiwan","Tayvan","Tayvan","Taiwan","Taiwan","Tajwan"}}},
{"CN",{{"China","Китай","Китай","China","China","Chiny"},{"China","Kitay","Kitay","China","China","Chiny"}}},
{"KP",{{"North Korea","Северная Корея","Північна Корея","Nordkorea","Corea del Norte","Korea Północna"},{"North Korea","Severnaya Koreya","Pivnichna Koreya","Nordkorea","Corea del Norte","Korea Polnocna"}}},
{"KR",{{"South Korea","Южная Корея","Південна Корея","Südkorea","Corea del Sur","Korea Południowa"},{"South Korea","Yuzhnaya Koreya","Pivdenna Koreya","Sudkorea","Corea del Sur","Korea Poludniowa"}}},
{"VN",{{"Vietnam","Вьетнам","В'єтнам","Vietnam","Vietnam","Wietnam"},{"Vietnam","Vetnam","V'yetnam","Vietnam","Vietnam","Wietnam"}}},
{"EG",{{"Egypt","Египет","Єгипет","Ägypten","Egipto","Egipt"},{"Egypt","Egipet","Yegipet","Agypten","Egipto","Egipt"}}},
{"CU",{{"Cuba","Куба","Куба","Kuba","Cuba","Kuba"},{"Cuba","Kuba","Kuba","Kuba","Cuba","Kuba"}}},
{"IL",{{"Israel","Израиль","Ізраїль","Israel","Israel","Izrael"},{"Israel","Izrail","Izrayil","Israel","Israel","Izrael"}}},
{"BG",{{"Bulgaria","Болгария","Болгарія","Bulgarien","Bulgaria","Bułgaria"},{"Bulgaria","Bolgariya","Bolgariya","Bulgarien","Bulgaria","Bulgaria"}}},
{"SE",{{"Sweden","Швеция","Швеція","Schweden","Suecia","Szwecja"},{"Sweden","Shvetsiya","Shvetsiya","Schweden","Suecia","Szwecja"}}},
{"FR",{{"France","Франция","Франція","Frankreich","Francia","Francja"},{"France","Frantsiya","Frantsiya","Frankreich","Francia","Francja"}}},
{"ES",{{"Spain","Испания","Іспанія","Spanien","España","Hiszpania"},{"Spain","Ispaniya","Ispaniya","Spanien","Espana","Hiszpania"}}},
{"IT",{{"Italy","Италия","Італія","Italien","Italia","Włochy"},{"Italy","Italiya","Italiya","Italien","Italia","Wlochy"}}},
{"BY",{{"Belarus","Беларусь","Білорусь","Belarus","Bielorrusia","Białoruś"},{"Belarus","Belarus","Bilorus","Belarus","Bielorrusia","Bialorus"}}},
{"RS",{{"Serbia","Сербия","Сербія","Serbien","Serbia","Serbia"},{"Serbia","Serbiya","Serbiya","Serbien","Serbia","Serbia"}}},
{"MD",{{"Moldova","Молдова","Молдова","Moldau","Moldavia","Mołdawia"},{"Moldova","Moldova","Moldova","Moldau","Moldavia","Moldawia"}}},
{"HU",{{"Hungary","Венгрия","Угорщина","Ungarn","Hungría","Węgry"},{"Hungary","Vengriya","Ugorshchina","Ungarn","Hungria","Wegry"}}},
{"AU",{{"Australia","Австралия","Австралія","Australien","Australia","Australia"},{"Australia","Avstraliya","Avstraliya","Australien","Australia","Australia"}}},
{"CA",{{"Canada","Канада","Канада","Kanada","Canadá","Kanada"},{"Canada","Kanada","Kanada","Kanada","Canada","Kanada"}}},
{"IR",{{"Iran","Иран","Іран","Iran","Irán","Iran"},{"Iran","Iran","Iran","Iran","Iran","Iran"}}},
{"IN",{{"India","Индия","Індія","Indien","India","Indie"},{"India","Indiya","Indiya","Indien","India","Indie"}}},
{"TR",{{"Turkey","Турция","Туреччина","Türkei","Turquía","Turcja"},{"Turkey","Turtsiya","Turechchina","Turkei","Turquia","Turcja"}}},
{"JP",{{"Japan","Япония","Японія","Japan","Japón","Japonia"},{"Japan","Yaponiya","Yaponiya","Japan","Japon","Japonia"}}},
{"SK",{{"Slovakia","Словакия","Словаччина","Slowakei","Eslovaquia","Słowacja"},{"Slovakia","Slovakiya","Slovachchina","Slowakei","Eslovaquia","Slowacja"}}},
{"LT",{{"Lithuania","Литва","Литва","Litauen","Lituania","Litwa"},{"Lithuania","Litva","Litva","Litauen","Lituania","Litwa"}}},
{"LV",{{"Latvia","Латвия","Латвія","Lettland","Letonia","Łotwa"},{"Latvia","Latviya","Latviya","Lettland","Letonia","Lotwa"}}},
{"EE",{{"Estonia","Эстония","Естонія","Estland","Estonia","Estonia"},{"Estonia","Estoniya","Estoniya","Estland","Estonia","Estonia"}}},
{"BE",{{"Belgium","Бельгия","Бельгія","Belgien","Bélgica","Belgia"},{"Belgium","Belgiya","Belgiya","Belgien","Belgica","Belgia"}}},
{"CH",{{"Switzerland","Швейцария","Швейцарія","Schweiz","Suiza","Szwajcaria"},{"Switzerland","Shveytsariya","Shveytsariya","Schweiz","Suiza","Szwajcaria"}}},
{"CO",{{"Colombia","Колумбия","Колумбія","Kolumbien","Colombia","Kolumbia"},{"Colombia","Kolumbiya","Kolumbiya","Kolumbien","Colombia","Kolumbia"}}},
{"DK",{{"Denmark","Дания","Данія","Dänemark","Dinamarca","Dania"},{"Denmark","Daniya","Daniya","Danemark","Dinamarca","Dania"}}},
{"FI",{{"Finland","Финляндия","Фінляндія","Finnland","Finlandia","Finlandia"},{"Finland","Finlyandiya","Finlyandiya","Finnland","Finlandia","Finlandia"}}},
{"GR",{{"Greece","Греция","Греція","Griechenland","Grecia","Grecja"},{"Greece","Gretsiya","Gretsiya","Griechenland","Grecia","Grecja"}}},
{"HR",{{"Croatia","Хорватия","Хорватія","Kroatien","Croacia","Chorwacja"},{"Croatia","Khorvatiya","Khorvatiya","Kroatien","Croacia","Chorwacja"}}},
{"ID",{{"Indonesia","Индонезия","Індонезія","Indonesien","Indonesia","Indonezja"},{"Indonesia","Indoneziya","Indoneziya","Indonesien","Indonesia","Indonezja"}}},
{"IE",{{"Ireland","Ирландия","Ірландія","Irland","Irlanda","Irlandia"},{"Ireland","Irlandiya","Irlandiya","Irland","Irlanda","Irlandia"}}},
{"LU",{{"Luxembourg","Люксембург","Люксембург","Luxemburg","Luxemburgo","Luksemburg"},{"Luxembourg","Lyuksemburg","Lyuksemburg","Luxemburg","Luxemburgo","Luksemburg"}}},
{"NL",{{"Netherlands","Нидерланды","Нідерланди","Niederlande","Países Bajos","Holandia"},{"Netherlands","Niderlandy","Niderlandi","Niederlande","Paises Bajos","Holandia"}}},
{"NO",{{"Norway","Норвегия","Норвегія","Norwegen","Noruega","Norwegia"},{"Norway","Norvegiya","Norvegiya","Norwegen","Noruega","Norwegia"}}},
{"SI",{{"Slovenia","Словения","Словенія","Slowenien","Eslovenia","Słowenia"},{"Slovenia","Sloveniya","Sloveniya","Slowenien","Eslovenia","Slowenia"}}},
{"TH",{{"Thailand","Таиланд","Таїланд","Thailand","Tailandia","Tajlandia"},{"Thailand","Tailand","Tayiland","Thailand","Tailandia","Tajlandia"}}},
{"PT",{{"Portugal","Португалия","Португалія","Portugal","Portugal","Portugalia"},{"Portugal","Portugaliya","Portugaliya","Portugal","Portugal","Portugalia"}}},
{"MX",{{"Mexico","Мексика","Мексика","Mexiko","México","Meksyk"},{"Mexico","Meksika","Meksika","Mexiko","Mexico","Meksyk"}}},
{"BR",{{"Brazil","Бразилия","Бразилія","Brasilien","Brasil","Brazylia"},{"Brazil","Braziliya","Braziliya","Brasilien","Brasil","Brazylia"}}},
{"AR",{{"Argentina","Аргентина","Аргентина","Argentinien","Argentina","Argentyna"},{"Argentina","Argentina","Argentina","Argentinien","Argentina","Argentyna"}}},
{"ZA",{{"South Africa","ЮАР","ПАР","Südafrika","Sudáfrica","Republika Południowej Afryki"},{"South Africa","YuAR","PAR","Sudafrika","Sudafrica","Republika Poludniowej Afryki"}}},
{"PK",{{"Pakistan","Пакистан","Пакистан","Pakistan","Pakistán","Pakistan"},{"Pakistan","Pakistan","Pakistan","Pakistan","Pakistan","Pakistan"}}},
{"PH",{{"Philippines","Филиппины","Філіппіни","Philippinen","Filipinas","Filipiny"},{"Philippines","Filippiny","Filippini","Philippinen","Filipinas","Filipiny"}}},
};
static const char*priyom_display_country(const char*country){
 if(!country||!country[0])return "-";
 if(priyom_language==0)return country;
 for(const char*p=country;*p;p++)if(*p=='?')return country; // preserve explicit uncertainty
 const char*iso=priyom::qth::country_code(country);if(!iso)return country;
 for(const auto& item:priyom_country_names)if(priyom::qth::equals(iso,item.iso))return priyom_text(item.names);
 return country;
}

static constexpr PriyomText priyom_schedule={{"Schedule","Расписание","Розклад","Zeitplan","Horario","Harmonogram"},{"Schedule","Raspisanie","Rozklad","Zeitplan","Horario","Harmonogram"}};
#define PRIYOM_SCHEDULE (priyom_text(priyom_schedule))

static constexpr PriyomText priyom_utc_time={{"Universal time","Всемирное время","Всесвітній час","Weltzeit","Tiempo universal","Czas uniwersalny"},{"Universal time","Vsemirnoe vremya","Vsesvitniy chas","Weltzeit","Tiempo universal","Czas uniwersalny"}};
#define PRIYOM_UTC_TIME (priyom_text(priyom_utc_time))
static constexpr PriyomText priyom_full_schedule={{"Open full schedule on Priyom.org","Открыть полное расписание на Priyom.org","Відкрити повний розклад на Priyom.org","Vollständigen Zeitplan auf Priyom.org öffnen","Abrir el horario completo en Priyom.org","Otwórz pełny harmonogram na Priyom.org"},{"Open full schedule on Priyom.org","Otkryt polnoe raspisanie na Priyom.org","Vidkriti povniy rozklad na Priyom.org","Vollstandigen Zeitplan auf Priyom.org offnen","Abrir el horario completo en Priyom.org","Otworz pelny harmonogram na Priyom.org"}};
#define PRIYOM_FULL_SCHEDULE (priyom_text(priyom_full_schedule))

static constexpr PriyomText filter_filters={{"Filters","Фильтры","Фільтри","Filter","Filtros","Filtry"},{"Filters","Filtry","Filtry","Filter","Filtros","Filtry"}};
static constexpr PriyomText filter_any={{"All","Все","Усі","Alle","Todos","Wszystkie"},{"All","Vse","Usi","Alle","Todos","Wszystkie"}};
static constexpr PriyomText filter_mode={{"Mode","Режим","Режим","Modus","Modo","Tryb"},{"Mode","Rezhim","Rezhym","Modus","Modo","Tryb"}};
static constexpr PriyomText filter_apply={{"Apply","Применить","Застосувати","Anwenden","Aplicar","Zastosuj"},{"Apply","Primenit","Zastosuvaty","Anwenden","Aplicar","Zastosuj"}};
static constexpr PriyomText filter_clear={{"Clear","Очистить","Очистити","Löschen","Borrar","Wyczyść"},{"Clear","Ochistit","Ochystyty","Loschen","Borrar","Wyczysc"}};
static constexpr PriyomText filter_cancel={{"Cancel","Отмена","Скасувати","Abbrechen","Cancelar","Anuluj"},{"Cancel","Otmena","Skasuvaty","Abbrechen","Cancelar","Anuluj"}};
static constexpr PriyomText filter_invalid={{"Check kHz and HH:MM","Проверьте кГц и ЧЧ:ММ","Перевірте кГц і ГГ:ХХ","kHz und HH:MM prüfen","Revisa kHz y HH:MM","Sprawdź kHz i HH:MM"},{"Check kHz and HH:MM","Proverte kHz i HH:MM","Perevirte kHz i HH:MM","kHz und HH:MM prufen","Revisa kHz y HH:MM","Sprawdz kHz i HH:MM"}};
