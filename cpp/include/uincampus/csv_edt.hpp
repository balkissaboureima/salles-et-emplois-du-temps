#pragma once
#include <string>
#include "uincampus/emploi_du_temps.hpp"
namespace uin {
void sauvegarder_csv(const EmploiDuTemps& edt, const std::string& fichier_salles, const std::string& fichier_seances);
EmploiDuTemps charger_csv(const std::string& fichier_salles, const std::string& fichier_seances);
} // namespace uin
