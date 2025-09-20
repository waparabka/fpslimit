#include "plugin.hpp"


void c_plugin::update_hooked(const decltype(update_hook)& hook) {
	static bool initialized = false;

	if (!initialized && c_chat().reference() != nullptr && rakhook::initialize()) {
		initialized = true;

		rakhook::on_receive_packet += [](Packet* packet) -> bool {
			RakNet::BitStream* bs = new RakNet::BitStream(packet->data, packet->length, false);

			uint8_t id;
			bs->Read(id);

			if (id == PacketEnumeration::ID_CONNECTION_REQUEST_ACCEPTED)
				c_chat().reference()->add_message(-1, "{c43d5c}fpslimit by {ffffff}waparabka{c43d5c} loaded");

			delete bs;

			return true;
		};
		
		c_input().reference()->add_command("fps", [](const char* p) {
			auto fps = atoi(p);

			if (fps == 0) {
				framerate::fps = fps;
				c_chat().reference()->add_message(-1, "{c43d5c}[fpslimit]{ffffff} -> Ограничение кадров выключено"); return;
			}

			if (fps < 10) {
				c_chat().reference()->add_message(-1, "{c43d5c}[fpslimit]{ffffff} -> Установите значение от 10"); return;
			}
			
			framerate::set_framerate(fps);
			c_chat().reference()->add_message(-1, std::string("{c43d5c}[fpslimit]{ffffff} -> Ограничение кадров установлено на " + std::to_string(fps)).c_str());
		});
	}
	
	if (initialized)
		if (framerate::fps > 0)
			framerate::wait();

	return hook.call_trampoline();
}