// hyper-reV CPUID channel, header-only.
// Layout and key are copied from hyper-reV/shared/hypercall.hpp so the guest
// stub and the hypervisor agree byte for byte. send_hypercall lives in
// hc_stub.asm and is the only privileged-looking thing in this binary.
#pragma once
#include <cstdint>
#include <cstddef>
#include <intrin.h>

namespace hc
{
	// discovery CPUID leaf — called once at init to retrieve the boot key
	inline constexpr std::uint32_t discovery_leaf    = 0x4F4E5855;
	inline constexpr std::uint32_t discovery_subleaf = 0xDE7EC7;

	// dynamic key retrieved from hypervisor at runtime
	inline std::uint64_t allowed_key = 0;

	enum class type : std::uint64_t
	{
		test,
		curr_cr3,
		phys_mem_op,
		virt_mem_op,
		translate_va,
		hook_add,
		hook_remove,
		hide_page,
		rem_heap_size,
		add_log,
		flush_logs
	};

	union info
	{
		std::uint64_t val;

		struct
		{
			type type : 16;
			std::uint64_t key : 48;
		};
	};

	struct params
	{
		info info;
		std::uint64_t args[5];
	};
}

extern "C" std::uint64_t send_hypercall(const hc::params* params);

namespace hc
{
	namespace detail
	{
		inline std::uint64_t send(type t,
		                          std::uint64_t a0 = 0, std::uint64_t a1 = 0,
		                          std::uint64_t a2 = 0, std::uint64_t a3 = 0,
		                          std::uint64_t a4 = 0) noexcept
		{
			params p{};
			p.info.val = 0;
			p.info.key = allowed_key;
			p.info.type = t;
			p.args[0] = a0;
			p.args[1] = a1;
			p.args[2] = a2;
			p.args[3] = a3;
			p.args[4] = a4;
			return send_hypercall(&p);
		}
	}

	// must be called once before any hypercall — retrieves the per-boot key
	inline bool discover_key() noexcept
	{
		int regs[4] = {};
		__cpuidex(regs, static_cast<int>(discovery_leaf), static_cast<int>(discovery_subleaf));
		// EBX must contain "HVRC" magic
		if (static_cast<std::uint32_t>(regs[1]) != 0x48565243)
			return false;
		const std::uint64_t lo = static_cast<std::uint64_t>(static_cast<std::uint32_t>(regs[0]));
		const std::uint64_t hi = static_cast<std::uint64_t>(static_cast<std::uint32_t>(regs[3]));
		allowed_key = (hi << 32) | lo;
		return allowed_key != 0;
	}

	// 0x1337 when the hypervisor answers, anything else when it is absent.
	inline std::uint64_t test() noexcept { return detail::send(type::test); }
	inline std::uint64_t curr_cr3() noexcept { return detail::send(type::curr_cr3); }

	inline bool phys_copy(std::uintptr_t src_phys, std::uintptr_t dest_phys,
	                      std::uint64_t size) noexcept
	{
		return detail::send(type::phys_mem_op, src_phys, dest_phys, size) != 0;
	}

	inline bool virt_copy(std::uint64_t src_cr3, std::uintptr_t src_va,
	                      std::uint64_t dest_cr3, std::uintptr_t dest_va,
	                      std::uint64_t size) noexcept
	{
		return detail::send(type::virt_mem_op, src_cr3, src_va, dest_cr3, dest_va, size) != 0;
	}

	inline std::uintptr_t translate_va(std::uint64_t cr3, std::uintptr_t va) noexcept
	{
		return static_cast<std::uintptr_t>(detail::send(type::translate_va, cr3, va));
	}

	inline bool hook_add(std::uintptr_t target_gpa, std::uintptr_t shadow_gpa) noexcept
	{
		return detail::send(type::hook_add, target_gpa, shadow_gpa) != 0;
	}

	inline bool hook_remove(std::uintptr_t target_gpa) noexcept
	{
		return detail::send(type::hook_remove, target_gpa) != 0;
	}

	inline bool hide_page(std::uintptr_t target_gpa) noexcept
	{
		return detail::send(type::hide_page, target_gpa) != 0;
	}

	inline std::size_t rem_heap_size() noexcept
	{
		return static_cast<std::size_t>(detail::send(type::rem_heap_size));
	}
}
