#ifndef SAMP_HPP
#define SAMP_HPP

#include <RakHook/rakhook.hpp>


class c_chat {
public:
	c_chat*& reference() {
		return *(c_chat**)rakhook::samp_addr(0x26E8C8);
	}

	void add_message(unsigned long color, const char* text) {
		((void(__thiscall*)(c_chat*, unsigned long, const char*))rakhook::samp_addr(0x679F0))(this, color, text);
	}
};


class c_input {
	using cmdproc_t = void(__cdecl*)(const char*);
	
public:
	c_input*& reference() {
		return *(c_input**)rakhook::samp_addr(0x26E8CC);
	}
	
	void add_command(const char* name, cmdproc_t cmdproc) {
		((void(__thiscall*)(c_input*, const char*, cmdproc_t))rakhook::samp_addr(0x69000))(this, name, cmdproc);
	}
};


#endif // SAMP_HPP