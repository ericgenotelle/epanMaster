///=======================================================================================================================
///
/// @file instru.cpp
/// 
// 
/// @author Eric GENOTELLE
/// @date 2026
///
///=======================================================================================================================

#include "tools.h"

#include "midiinfo.h"
#include  "instru.h"
#include <initializer_list>

T_Instru instru;

void setupCard(uint8_t id, const char * name, uint8_t nbNotes, std::initializer_list<uint8_t> notes)
{
  instru.cards[id].id = id;
  instru.cards[id].nom = String(name);
  instru.cards[id].nbNotes = nbNotes;
  for (int i=0; i<NB_NOTES_MAX; i++) {
    if (i<nbNotes) {
      instru.cards[id].notesMidi[i] = notes.begin()[i];
    } else {
      instru.cards[id].notesMidi[i] = 0;
    }
  }
}

void debugInstru()
{
  DEBUG1(" --------------------- INSTRUMENT ---------------------");
  DEBUG2 ("Id:", instru.id);
  DEBUG2 ("Nom:", instru.nom);
  DEBUG2("nbCards:", instru.nbCards);
  for (int i=0; i<instru.nbCards; i++) {
    DEBUG4(" Card ", i, instru.cards[i].id, instru.cards[i].nom);
    for (int j=0; j<instru.cards[i].nbNotes; j++) {
      DEBUG3("  Note ", j, instru.cards[i].notesMidi[j] );
    }
  }
}


void setupInstru()
{

// ---------------------------------------------------------------------------------
// HandPAN
// ---------------------------------------------------------------------------------
#if defined(HANDPAN)

  setupCard(0, "HandPan1", 1, {
    MIDI_NOTE_C3 + MIDI_NOTE_A,       // 0
    MIDI_NOTE_C3 + MIDI_NOTE_B,       // 1
    MIDI_NOTE_C4 + MIDI_NOTE_C,       // 2
    MIDI_NOTE_C4 + MIDI_NOTE_D,       // 3
    MIDI_NOTE_C4 + MIDI_NOTE_E,       // 4
    MIDI_NOTE_C4 + MIDI_NOTE_F,       // 5
    MIDI_NOTE_C4 + MIDI_NOTE_G,       // 6
    MIDI_NOTE_C4 + MIDI_NOTE_A        // 7
  } );

  setupCard(1, "HandPan2", 6, {
    MIDI_NOTE_C3 + MIDI_NOTE_A_SHARP,       // 0
    MIDI_NOTE_C4 + MIDI_NOTE_C_SHARP,       // 1
    MIDI_NOTE_C4 + MIDI_NOTE_D_SHARP,       // 2
    MIDI_NOTE_C4 + MIDI_NOTE_F_SHARP,       // 3
    MIDI_NOTE_C4 + MIDI_NOTE_G_SHARP,       // 4
    MIDI_NOTE_C4 + MIDI_NOTE_A_SHARP,       // 5
    0,                                      // 6
    0,                                      // 7
  } );

  instru.id = SD_HANDPAN;
  instru.nom = String("HandPan");
  instru.nbCards = 1; // TBD

#endif // HANDPAN



// ---------------------------------------------------------------------------------
// TENOR BASS
// ---------------------------------------------------------------------------------
#if defined (TENORBASS)   

  setupCard(&sdTenorBass1, SD_TENORBASS1, "Tenor Bass 1", 5, {
      MIDI_NOTE_C1 + MIDI_NOTE_F,       // 0
      MIDI_NOTE_C1 + MIDI_NOTE_A,       // 1
      MIDI_NOTE_C2 + MIDI_NOTE_C_SHARP,       // 2
      MIDI_NOTE_C2 + MIDI_NOTE_F,       // 3
      MIDI_NOTE_C2 + MIDI_NOTE_A,       // 4
      0,       // 5
      0,       // 6
      0,       // 7
    });

  setupCard(&sdTenorBass2, SD_TENORBASS2, "Tenor Bass 2", 5, {
      MIDI_NOTE_C1 + MIDI_NOTE_F_SHARP,       // 0
      MIDI_NOTE_C1 + MIDI_NOTE_B_FLAT,       // 1
      MIDI_NOTE_C2 + MIDI_NOTE_D,       // 2
      MIDI_NOTE_C2 + MIDI_NOTE_F_SHARP,       // 3
      MIDI_NOTE_C2 + MIDI_NOTE_B_FLAT,       // 4
      0,       // 5
      0,       // 6
      0,       // 7
    });

  setupCard(&sdTenorBass3, SD_TENORBASS3, "Tenor Bass 3", 5, {
    MIDI_NOTE_C1 + MIDI_NOTE_G,       // 0
    MIDI_NOTE_C1 + MIDI_NOTE_B,       // 1
    MIDI_NOTE_C2 + MIDI_NOTE_E_FLAT,       // 2
    MIDI_NOTE_C2 + MIDI_NOTE_G,       // 3
    MIDI_NOTE_C2 + MIDI_NOTE_B,       // 4
    0,       // 5
    0,       // 6
    0,       // 7
  });


  setupCard(&sdTenorBass4, SD_TENORBASS4, "Tenor Bass 4", 5, {
    MIDI_NOTE_C1 + MIDI_NOTE_G_SHARP,  // 0
    MIDI_NOTE_C2 + MIDI_NOTE_C,       // 1
    MIDI_NOTE_C2 + MIDI_NOTE_E,       // 2
    MIDI_NOTE_C2 + MIDI_NOTE_G_SHARP,      // 3
    MIDI_NOTE_C3 + MIDI_NOTE_C,       // 4
    0,       // 5
    0,       // 6
    0,       // 7
  });

  instru.id = SD_TENORBASS;
  instru.nom = String("Tenor Bass");    
  instru.nbCards = 4;
  instru.cards[0] = &sdTenorBass1; 
  instru.cards[1] = &sdTenorBass2;
  instru.cards[2] = &sdTenorBass3;
  instru.cards[3] = &sdTenorBass4;

};
#endif //TENORBASS


// ---------------------------------------------------------------------------------
// DOUBLE GUITAR
// ---------------------------------------------------------------------------------
#if defined(DOUBLEGUITAR)

  T_Card sdDoubleGuitar1a;
  T_Card sdDoubleGuitar1b;
  T_Card sdDoubleGuitar2a;
  T_Card sdDoubleGuitar2b;


  setupCard(&sdDoubleGuitar1a, SD_DOUBLEGUITAR1A, "Double Guitar 1a", 8, {
    MIDI_NOTE_C2 + MIDI_NOTE_C_SHARP,       // 0
    MIDI_NOTE_C2 + MIDI_NOTE_E_FLAT,       // 1
    MIDI_NOTE_C2 + MIDI_NOTE_F,       // 2
    MIDI_NOTE_C2 + MIDI_NOTE_G,       // 3
    MIDI_NOTE_C2 + MIDI_NOTE_A,       // 4
    MIDI_NOTE_C2 + MIDI_NOTE_B,       // 5
    MIDI_NOTE_C3 + MIDI_NOTE_C_SHARP,       // 6
    MIDI_NOTE_C3 + MIDI_NOTE_E_FLAT,       // 7
  });

  setupCard(&sdDoubleGuitar1b, SD_DOUBLEGUITAR1B, "Double Guitar 1b", 2, {
    MIDI_NOTE_C3 + MIDI_NOTE_F,       // 0
    MIDI_NOTE_C3 + MIDI_NOTE_G,       // 1
    0,       // 2
    0,       // 3
    0,       // 4
    0,       // 5
    0,       // 6
    0        // 7
  });

  setupCard(&sdDoubleGuitar2a, SD_DOUBLEGUITAR2A, "Double Guitar 2a", 8, {
    MIDI_NOTE_C2 + MIDI_NOTE_D,       // 0
    MIDI_NOTE_C2 + MIDI_NOTE_E,       // 1
    MIDI_NOTE_C2 + MIDI_NOTE_F_SHARP,       // 2
    MIDI_NOTE_C2 + MIDI_NOTE_G_SHARP,       // 3
    MIDI_NOTE_C2 + MIDI_NOTE_B_FLAT,       // 4
    MIDI_NOTE_C3 + MIDI_NOTE_C,       // 5
    MIDI_NOTE_C3 + MIDI_NOTE_D,       // 6
    MIDI_NOTE_C3 + MIDI_NOTE_E,       // 7
  });

  setupCard(&sdDoubleGuitar2b, SD_DOUBLEGUITAR2B, "Double Guitar 2b", 2, {
    MIDI_NOTE_C3 + MIDI_NOTE_F_SHARP,       // 0
    MIDI_NOTE_C3 + MIDI_NOTE_G_SHARP,       // 1
    0,       // 2
    0,       // 3
    0,       // 4
    0,       // 5
    0,       // 6
    0        // 7
  });

  instru.id = SD_DOUBLEGUITAR;
  instru.nom = String("Double Guitar");
  instru.nbCards = 4; 
  instru.cards[0] = &sdDoubleGuitar1a;
  instru.cards[1] = &sdDoubleGuitar1b;
  instru.cards[2] = &sdDoubleGuitar2a;
  instru.cards[3] = &sdDoubleGuitar2b;

#endif  // DOUBLEGUITAR

} 
