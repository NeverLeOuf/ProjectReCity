// Buffers sparse.
//   Écrit : P-08 (requête sparse + import, porte SPI 1/2).
//   Squelette (SETUP_ERROR) : P-06 (S_gpu), P-07 (porte SPR), P-09 (porte SPI 2/2), P-10 (drapeau BIND_SLOW).
#include "cases.h"
#include "vk_context.h"

namespace recity::memprobe {

// P-08 Requête sparse + import (porte SPI, première moitié) : vkGetPhysicalDeviceExternalBufferProperties avec les
// flags sparse du GPU et HOST_ALLOCATION, puis création d'un buffer de 1 Gio avec VkExternalMemoryBufferCreateInfo.
int case_p08(const ChildArgs&, VkContext* vk, CaseOutput& out) {
    const Capabilities& c = vk->caps;
    if (!c.external_memory_host || !c.sparse_binding || !c.sparse_residency_buffer) {
        out.note = "extension d'import ou sparseResidencyBuffer absente";
        return exit_unsupported;
    }
    VkBufferCreateFlags flags = VK_BUFFER_CREATE_SPARSE_BINDING_BIT | VK_BUFFER_CREATE_SPARSE_RESIDENCY_BIT;
    if (c.sparse_residency_aliased) flags |= VK_BUFFER_CREATE_SPARSE_ALIASED_BIT;
    VkPhysicalDeviceExternalBufferInfo info{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTERNAL_BUFFER_INFO};
    info.flags = flags;
    info.usage = VkContext::kProbeUsage;
    info.handleType = VK_EXTERNAL_MEMORY_HANDLE_TYPE_HOST_ALLOCATION_BIT_EXT;
    VkExternalBufferProperties props{VK_STRUCTURE_TYPE_EXTERNAL_BUFFER_PROPERTIES};
    vk->vk.vkGetPhysicalDeviceExternalBufferProperties(vk->physical, &info, &props);
    const VkExternalMemoryFeatureFlags features = props.externalMemoryProperties.externalMemoryFeatures;
    out.values.field("external_memory_features", static_cast<std::uint32_t>(features)).field("aliased", c.sparse_residency_aliased);
    const bool importable = (features & VK_EXTERNAL_MEMORY_FEATURE_IMPORTABLE_BIT) != 0;
    out.check("importable", importable);
    if (!importable) {
        out.note = "sparse + host import non supporté par le driver (IMPORTABLE_BIT absent)";
        return exit_unsupported;
    }

    VkExternalMemoryBufferCreateInfo ebci{VK_STRUCTURE_TYPE_EXTERNAL_MEMORY_BUFFER_CREATE_INFO};
    ebci.handleTypes = VK_EXTERNAL_MEMORY_HANDLE_TYPE_HOST_ALLOCATION_BIT_EXT;
    VkBufferCreateInfo bci{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO, &ebci};
    bci.flags = flags;
    bci.size = 1ull << 30;
    bci.usage = VkContext::kProbeUsage;
    VkBuffer buffer = VK_NULL_HANDLE;
    const VkResult r = vk->vk.vkCreateBuffer(vk->device, &bci, nullptr, &buffer);
    if (buffer) vk->vk.vkDestroyBuffer(vk->device, buffer, nullptr);
    out.values.field("create_result", vk_result_name(r));
    out.check("create_sparse_import_buffer", r == VK_SUCCESS);
    return out.all_checks_ok() ? exit_pass : exit_fail;
}

// P-06 Taille max d'un buffer sparse (mesure S_gpu). À écrire : vkCreateBuffer(SPARSE_BINDING | SPARSE_RESIDENCY)
// par dichotomie au pas de 64 Kio depuis min(maxBufferSize, sparseAddressSpaceSize) ; sur la taille retenue, une page
// device-local liée à l'offset 0 et une à la fin (vkQueueBindSparse), écrites et relues par BDA. values : "s_gpu".
int case_p06(const ChildArgs& a, VkContext* vk, CaseOutput& out) { return not_implemented(a, vk, out); }

// P-07 Sparse device-local (porte SPR). À écrire : buffer sparse de 1 Gio, 256 pages device-local à des offsets
// dispersés (graine), une page zéro liée en alias sur 16 offsets, écriture et lecture BDA, déliaison puis reliaison
// de 64 pages ailleurs.
int case_p07(const ChildArgs& a, VkContext* vk, CaseOutput& out) { return not_implemented(a, vk, out); }

// P-09 Sparse + import de bout en bout (porte SPI, seconde moitié). À écrire : buffer de P-08 (1 Gio), section de
// 64 Mio importée comme en P-04, 64 pages liées à des VA dispersées ; CPU -> GPU par BDA, GPU -> CPU après la fence,
// remappage d'une page, une page à deux VA.
int case_p09(const ChildArgs& a, VkContext* vk, CaseOutput& out) { return not_implemented(a, vk, out); }

// P-10 Latence de liaison (drapeau BIND_SLOW). À écrire : lots de 1, 64 et 1024 liaisons, 200 répétitions, temps de
// vkQueueBindSparse au signal du sémaphore timeline. values : p50/p95 par lot, "bind_p95_64_ms".
int case_p10(const ChildArgs& a, VkContext* vk, CaseOutput& out) { return not_implemented(a, vk, out); }

}  // namespace recity::memprobe
