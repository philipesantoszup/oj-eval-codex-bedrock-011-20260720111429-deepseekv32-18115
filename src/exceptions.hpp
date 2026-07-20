#ifndef SJTU_EXCEPTIONS_HPP
#define SJTU_EXCEPTIONS_HPP

#include <cstddef>
#include <cstring>
#include <string>

namespace sjtu {

class exception {
protected:
	const std::string variant = "";
	std::string detail = "";
public:
	exception() {}
	exception(const exception &ec) : variant(ec.variant), detail(ec.detail) {}
	virtual std::string what() {
		return variant + " " + detail;
	}
};

class index_out_of_bound : public exception {
public:
    index_out_of_bound() {
        const_cast<std::string&>(variant) = "index_out_of_bound";
    }
    index_out_of_bound(const index_out_of_bound &ec) : exception(ec) {}
};

class runtime_error : public exception {
public:
    runtime_error() {
        const_cast<std::string&>(variant) = "runtime_error";
    }
    runtime_error(const runtime_error &ec) : exception(ec) {}
    runtime_error(const std::string& msg) {
        const_cast<std::string&>(variant) = "runtime_error";
        detail = msg;
    }
};

class invalid_iterator : public exception {
public:
    invalid_iterator() {
        const_cast<std::string&>(variant) = "invalid_iterator";
    }
    invalid_iterator(const invalid_iterator &ec) : exception(ec) {}
};

class container_is_empty : public exception {
public:
    container_is_empty() {
        const_cast<std::string&>(variant) = "container_is_empty";
    }
    container_is_empty(const container_is_empty &ec) : exception(ec) {}
};
}

#endif
