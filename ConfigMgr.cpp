#include "ConfigMgr.h"

ConfigMgr::ConfigMgr()
{	
	// 先获取当前工作目录
	boost::filesystem::path current_path = boost::filesystem::current_path();
	// 再拼接，path是一个类 重载了 / 的运算符
	boost::filesystem::path config_path = current_path / "config.ini";
	std::cout << "Config file path: " << config_path.string() << std::endl;

	boost::property_tree::ptree pt;
	boost::property_tree::read_ini(config_path.string(), pt);
	for (const auto& section_pair : pt) {
		const std::string& section_name = section_pair.first;
		const boost::property_tree::ptree& section_tree = section_pair.second;
		std::map<std::string, std::string> section_config;
		for (const auto& key_value_pair : section_tree) {
			const std::string& key = key_value_pair.first;
			const std::string& value = key_value_pair.second.get_value<std::string>();
			section_config[key] = value;
		}

		SectionInfo sectionInfo;
		sectionInfo._section_datas = section_config;
		_config_map[section_name] = sectionInfo;
	}
}
