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

#ifndef WL_LOGIC_PROMETHEUS_EXPORTER_H
#define WL_LOGIC_PROMETHEUS_EXPORTER_H

#include <string>

namespace Widelands {
class Game;
}  // namespace Widelands

/**
 * Exports game statistics to Prometheus text format.
 *
 * This exporter writes metrics to a file in the Prometheus exposition format,
 * which can be scraped by node_exporter's textfile collector.
 *
 * Metrics exported include:
 * - Per-player ware stocks
 * - Per-player worker stocks
 * - General player statistics (buildings, land size, productivity)
 * - Military statistics (casualties, kills, strength)
 * - Naval statistics (ships, victories)
 */
namespace PrometheusExporter {

/**
 * Export game metrics to a Prometheus-format file.
 *
 * The file is written atomically by first writing to a .tmp file,
 * then renaming it to the target path.
 *
 * @param game The game instance to export metrics from
 * @param export_path Path to the output .prom file
 * @return true if export succeeded, false on error
 */
bool export_metrics(const Widelands::Game& game, const std::string& export_path);

}  // namespace PrometheusExporter

#endif  // WL_LOGIC_PROMETHEUS_EXPORTER_H
