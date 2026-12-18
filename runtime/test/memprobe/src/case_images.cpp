// Images.
//   Squelette (SETUP_ERROR) : P-12 (drapeau IMG4G).
#include "cases.h"

namespace recity::memprobe {

// P-12 Images au-delà de 4 Gio (drapeau IMG4G), avec --allow-large. À écrire : une allocation device-local de
// 4,5 Gio, 18 images de 256 Mio liées à la suite, chacune remplie d'une valeur propre puis relue ; values : "img4g" =
// vrai si une image relit la valeur d'une autre. Moins de 4,5 Gio de VRAM : SKIPPED_RESOURCE.
int case_p12(const ChildArgs& a, VkContext* vk, CaseOutput& out) { return not_implemented(a, vk, out); }

}  // namespace recity::memprobe
