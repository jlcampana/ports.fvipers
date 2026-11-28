// Fighting Vipers: Extras (los personajes ocultos del arcade). docs/worklog.md.
//
// Las fichas de los jugadores (punteros en 0x500804 y 0x500808, como en VF2 y Sonic the Fighters)
// llevan el id del luchador en +0x1b0 (+0x1b1: el elegido, que se repone en cada escenario). Ids: 0
// Jane, 1 Grace, 2 Honey, 3 Tokio, 4 Bahn, 5 Picky, 6 Raxel, 7 Sanman, 8 Mahler, 9 B.M., 10 Sonic (un
// modelo oculto en la ROM del arcade; el marcador no tiene su nombre). El modo del juego en 0x500030:
// 5 la selección, 7 la presentación del combate (ya elegido, el modelo aún sin cargar), 9 el
// combate. En la selección (el luchador bajo el cursor, +0x1b0) y en el 7, el luchador de la casilla
// indicada se cambia por el secreto: así se cargan su nombre y su modelo (en el 7 solo, ya es tarde).
#include "game/game.h"
#include "machine/model2a.h"

namespace fvipers {

const uint8_t SECRET_ID[] = { 0, 8, 9, 10 };   // (0: ninguno)

extern const game::option OPTIONS[];
const game::option OPTIONS[] = {
	{ "secret_character", "Secret character",
	  "Play as one of the arcade's hidden fighters: whoever picks the fighter chosen below at the player select "
	  "plays as it (either player). Sonic is a model left in the arcade's program (no name on the HUD).",
	  { "Off", "Mahler", "B.M.", "Sonic" }, 0 },
	{ "secret_slot", "Secret character's place",
	  "The fighter that becomes the secret character when picked.",
	  { "Jane", "Grace", "Honey", "Tokio", "Bahn", "Picky", "Raxel", "Sanman" }, 0 },
};
extern const int N_OPTIONS_EXT;
const int N_OPTIONS_EXT = 2;

void frame(model2a &m, const int *v)
{
	const int who = v[0] >= 0 && v[0] < 4 ? v[0] : 0;
	const uint8_t mode = m.peek8(0x500030);
	if (!who || (mode != 5 && mode != 7)) return;
	for (int p = 0; p < 2; p++) {
		const uint32_t f = m.peek32(0x500804 + 4 * p);
		if (f < 0x500000 || f >= 0x600000) continue;
		const uint8_t slot = uint8_t(v[1] & 7);
		if (m.peek8(f + 0x1b0) == slot || m.peek8(f + 0x1b1) == slot) {
			m.poke8(f + 0x1b0, SECRET_ID[who]);
			m.poke8(f + 0x1b1, SECRET_ID[who]);
		}
	}
}

} // namespace fvipers
