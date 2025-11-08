/*
 * Copyright (C) 2025 by the Widelands Development Team
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * as published by the Free Software Foundation; either version 2
 * of the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, see <https://www.gnu.org/licenses/>.
 *
 */

#include "logic/prometheus_exporter.h"

#include <cstdio>
#include <fstream>
#include <sstream>

#include "base/log.h"
#include "logic/game.h"
#include "logic/map_objects/tribes/tribe_descr.h"
#include "logic/player.h"

namespace PrometheusExporter {

namespace {

/**
 * Sanitize a label value for Prometheus format.
 * Escapes backslashes, newlines, and double quotes.
 */
std::string sanitize_label(const std::string& value) {
	std::string result;
	result.reserve(value.size());

	for (char c : value) {
		switch (c) {
		case '\\':
			result += "\\\\";
			break;
		case '\n':
			result += "\\n";
			break;
		case '"':
			result += "\\\"";
			break;
		default:
			result += c;
		}
	}

	return result;
}

/**
 * Write a metric line to the output stream.
 */
void write_metric(std::ofstream& file,
                  const std::string& metric_name,
                  const std::string& labels,
                  uint32_t value) {
	file << metric_name << "{" << labels << "} " << value << "\n";
}

}  // namespace

bool export_metrics(const Widelands::Game& game, const std::string& export_path) {
	if (export_path.empty()) {
		return false;
	}

	// Write to temporary file first for atomic operation
	const std::string temp_path = export_path + ".tmp";

	try {
		std::ofstream file(temp_path);
		if (!file.is_open()) {
			log_warn("PrometheusExporter: Failed to open file '%s' for writing\n",
			         temp_path.c_str());
			return false;
		}

		// Get general statistics
		const Widelands::Game::GeneralStatsVector& gen_stats = game.get_general_statistics();

		// Iterate over all players
		const Widelands::PlayerNumber nr_players = game.map().get_nrplayers();
		for (Widelands::PlayerNumber p = 1; p <= nr_players; ++p) {
			const Widelands::Player* player = game.get_player(p);
			if (player == nullptr) {
				continue;
			}

			const std::string player_label = "player=\"" + std::to_string(p) + "\"";
			const Widelands::TribeDescr& tribe = player->tribe();

			// Export general player statistics
			if (p <= gen_stats.size() && !gen_stats[p - 1].land_size.empty()) {
				const Widelands::Game::GeneralStats& stats = gen_stats[p - 1];
				const size_t last_idx = stats.land_size.size() - 1;

				// HELP headers (write once for first player)
				if (p == 1) {
					file << "# HELP widelands_player_land_size Territory size for player\n";
					file << "# TYPE widelands_player_land_size gauge\n";
				}
				write_metric(file, "widelands_player_land_size", player_label,
				             stats.land_size[last_idx]);

				if (p == 1) {
					file << "# HELP widelands_player_nr_workers Total workers for player\n";
					file << "# TYPE widelands_player_nr_workers gauge\n";
				}
				write_metric(file, "widelands_player_nr_workers", player_label,
				             stats.nr_workers[last_idx]);

				if (p == 1) {
					file << "# HELP widelands_player_nr_buildings Total buildings for player\n";
					file << "# TYPE widelands_player_nr_buildings gauge\n";
				}
				write_metric(file, "widelands_player_nr_buildings", player_label,
				             stats.nr_buildings[last_idx]);

				if (p == 1) {
					file << "# HELP widelands_player_nr_wares Total wares for player\n";
					file << "# TYPE widelands_player_nr_wares gauge\n";
				}
				write_metric(file, "widelands_player_nr_wares", player_label, stats.nr_wares[last_idx]);

				if (p == 1) {
					file << "# HELP widelands_player_productivity Average productivity for player "
					        "(0-10000)\n";
					file << "# TYPE widelands_player_productivity gauge\n";
				}
				write_metric(file, "widelands_player_productivity", player_label,
				             stats.productivity[last_idx]);

				if (p == 1) {
					file << "# HELP widelands_player_casualties_total Total casualties for player\n";
					file << "# TYPE widelands_player_casualties_total counter\n";
				}
				write_metric(file, "widelands_player_casualties_total", player_label,
				             stats.nr_casualties[last_idx]);

				if (p == 1) {
					file << "# HELP widelands_player_kills_total Total kills for player\n";
					file << "# TYPE widelands_player_kills_total counter\n";
				}
				write_metric(file, "widelands_player_kills_total", player_label,
				             stats.nr_kills[last_idx]);

				if (p == 1) {
					file << "# HELP widelands_player_military_strength Military strength for player\n";
					file << "# TYPE widelands_player_military_strength gauge\n";
				}
				write_metric(file, "widelands_player_military_strength", player_label,
				             stats.miltary_strength[last_idx]);

				if (p == 1) {
					file << "# HELP widelands_player_nr_ships Total ships for player\n";
					file << "# TYPE widelands_player_nr_ships gauge\n";
				}
				write_metric(file, "widelands_player_nr_ships", player_label, stats.nr_ships[last_idx]);

				if (p == 1) {
					file << "# HELP widelands_player_naval_victories_total Total naval victories for "
					        "player\n";
					file << "# TYPE widelands_player_naval_victories_total counter\n";
				}
				write_metric(file, "widelands_player_naval_victories_total", player_label,
				             stats.nr_naval_victories[last_idx]);

				if (p == 1) {
					file << "# HELP widelands_player_naval_losses_total Total naval losses for player\n";
					file << "# TYPE widelands_player_naval_losses_total counter\n";
				}
				write_metric(file, "widelands_player_naval_losses_total", player_label,
				             stats.nr_naval_losses[last_idx]);

				if (p == 1) {
					file << "# HELP widelands_player_msites_lost_total Total military sites lost for "
					        "player\n";
					file << "# TYPE widelands_player_msites_lost_total counter\n";
				}
				write_metric(file, "widelands_player_msites_lost_total", player_label,
				             stats.nr_msites_lost[last_idx]);

				if (p == 1) {
					file << "# HELP widelands_player_msites_defeated_total Total military sites "
					        "defeated for player\n";
					file << "# TYPE widelands_player_msites_defeated_total counter\n";
				}
				write_metric(file, "widelands_player_msites_defeated_total", player_label,
				             stats.nr_msites_defeated[last_idx]);

				if (p == 1) {
					file << "# HELP widelands_player_civil_blds_lost_total Total civilian buildings "
					        "lost for player\n";
					file << "# TYPE widelands_player_civil_blds_lost_total counter\n";
				}
				write_metric(file, "widelands_player_civil_blds_lost_total", player_label,
				             stats.nr_civil_blds_lost[last_idx]);

				if (p == 1) {
					file << "# HELP widelands_player_civil_blds_defeated_total Total civilian buildings "
					        "defeated for player\n";
					file << "# TYPE widelands_player_civil_blds_defeated_total counter\n";
				}
				write_metric(file, "widelands_player_civil_blds_defeated_total", player_label,
				             stats.nr_civil_blds_defeated[last_idx]);
			}

			// Export ware stocks
			if (p == 1) {
				file << "# HELP widelands_ware_stock Current stock of wares per player\n";
				file << "# TYPE widelands_ware_stock gauge\n";
			}
			for (Widelands::DescriptionIndex ware_idx : tribe.wares()) {
				const std::vector<uint32_t>* stock_stats = player->get_ware_stock_statistics(ware_idx);
				if (stock_stats != nullptr && !stock_stats->empty()) {
					const std::string ware_name = sanitize_label(tribe.get_ware_descr(ware_idx)->name());
					std::string labels =
					   player_label + ",ware=\"" + ware_name + "\",ware_descname=\"" +
					   sanitize_label(tribe.get_ware_descr(ware_idx)->descname().c_str()) + "\"";
					write_metric(file, "widelands_ware_stock", labels, stock_stats->back());
				}
			}

			// Export ware production totals
			if (p == 1) {
				file << "# HELP widelands_ware_produced_total Total wares produced per player\n";
				file << "# TYPE widelands_ware_produced_total counter\n";
			}
			for (Widelands::DescriptionIndex ware_idx : tribe.wares()) {
				const std::vector<uint32_t>* prod_stats = player->get_ware_production_statistics(ware_idx);
				if (prod_stats != nullptr && !prod_stats->empty()) {
					const std::string ware_name = sanitize_label(tribe.get_ware_descr(ware_idx)->name());
					std::string labels =
					   player_label + ",ware=\"" + ware_name + "\",ware_descname=\"" +
					   sanitize_label(tribe.get_ware_descr(ware_idx)->descname().c_str()) + "\"";
					// Sum all production to get total
					uint32_t total = 0;
					for (uint32_t val : *prod_stats) {
						total += val;
					}
					write_metric(file, "widelands_ware_produced_total", labels, total);
				}
			}

			// Export ware consumption totals
			if (p == 1) {
				file << "# HELP widelands_ware_consumed_total Total wares consumed per player\n";
				file << "# TYPE widelands_ware_consumed_total counter\n";
			}
			for (Widelands::DescriptionIndex ware_idx : tribe.wares()) {
				const std::vector<uint32_t>* cons_stats =
				   player->get_ware_consumption_statistics(ware_idx);
				if (cons_stats != nullptr && !cons_stats->empty()) {
					const std::string ware_name = sanitize_label(tribe.get_ware_descr(ware_idx)->name());
					std::string labels =
					   player_label + ",ware=\"" + ware_name + "\",ware_descname=\"" +
					   sanitize_label(tribe.get_ware_descr(ware_idx)->descname().c_str()) + "\"";
					// Sum all consumption to get total
					uint32_t total = 0;
					for (uint32_t val : *cons_stats) {
						total += val;
					}
					write_metric(file, "widelands_ware_consumed_total", labels, total);
				}
			}

			// Export worker stocks
			if (p == 1) {
				file << "# HELP widelands_worker_stock Current stock of workers per player\n";
				file << "# TYPE widelands_worker_stock gauge\n";
			}
			for (Widelands::DescriptionIndex worker_idx : tribe.workers()) {
				const std::vector<uint32_t>* stock_stats =
				   player->get_worker_stock_statistics(worker_idx);
				if (stock_stats != nullptr && !stock_stats->empty()) {
					const std::string worker_name =
					   sanitize_label(tribe.get_worker_descr(worker_idx)->name());
					std::string labels =
					   player_label + ",worker=\"" + worker_name + "\",worker_descname=\"" +
					   sanitize_label(tribe.get_worker_descr(worker_idx)->descname().c_str()) + "\"";
					write_metric(file, "widelands_worker_stock", labels, stock_stats->back());
				}
			}
		}

		// Final status metric
		file << "# HELP widelands_exporter_up Prometheus exporter is running\n";
		file << "# TYPE widelands_exporter_up gauge\n";
		file << "widelands_exporter_up 1\n";

		file.close();

		// Atomic rename
		if (std::rename(temp_path.c_str(), export_path.c_str()) != 0) {
			log_warn("PrometheusExporter: Failed to rename '%s' to '%s'\n", temp_path.c_str(),
			         export_path.c_str());
			return false;
		}

		return true;

	} catch (const std::exception& e) {
		log_warn("PrometheusExporter: Exception during export: %s\n", e.what());
		// Clean up temp file if it exists
		std::remove(temp_path.c_str());
		return false;
	}
}

}  // namespace PrometheusExporter
