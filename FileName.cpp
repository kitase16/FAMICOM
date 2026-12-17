#include <iostream>
#include <cstdint>
#include <vector>
#include <functional>

#include <memory>
#include <map>

struct int4_t {
	std::int8_t V = 0;

	bool Cut() {
		V &= 0x0F;
		return true;
	}


};
struct uint4_t {
	std::int8_t V = 0;

	bool Cut() {
		V &= 0x8F;
		return true;
	}
};

struct Byte4 {

	union {
		struct { uint4_t _; };


		union {
			int4_t Signed;
			uint4_t UnSigned;
		};
	};

};
struct st4004{
	Byte4 A, B;
	virtual std::function<const Byte4&(const Byte4&, const Byte4&)>MkLambada() = 0;
};

struct A6502 {
	std::shared_ptr<st4004> CPUa;
	std::shared_ptr<st4004> CPUb;
	virtual std::function<const Byte4&(const Byte4&, const Byte4&)>MkLambadaA() = 0;
	virtual std::function<const Byte4&(const Byte4&, const Byte4&)>MkLambadaB() = 0;
};


struct X6502 {
	A6502 A, B;
	Byte4 Memory[1 << 12][3]{ { {},{},{}, }, };
	virtual std::function<const std::uint8_t&(const A6502&, const A6502&)>MkLambada() = 0;
	virtual std::function<const std::uint8_t&(const A6502&, const A6502&)>MkLambadaA() = 0;
	virtual std::function<const std::uint8_t&(const A6502&, const A6502&)>MkLambadaB() = 0;
	virtual std::function<const std::uint8_t&(const A6502&, const A6502&)>MkLambadaC() = 0;
};


