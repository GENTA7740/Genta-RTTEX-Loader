#pragma once
#include <string_view>
#include <boost/signals2/signal.hpp>
struct Entity {
	std::string_view m_label;
	boost::signals2::signal<void()> m_signal;
};