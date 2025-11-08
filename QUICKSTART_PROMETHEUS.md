# Widelands Prometheus Exporter - Quick Start Guide

Get started with Widelands metrics monitoring in 5 minutes.

## Prerequisites

- Widelands compiled with Prometheus exporter support
- Prometheus installed ([download](https://prometheus.io/download/))
- node_exporter installed ([download](https://github.com/prometheus/node_exporter))
- Grafana installed (optional, for dashboards) ([download](https://grafana.com/grafana/download))

## Quick Install (macOS)

```bash
# Install Prometheus stack
brew install prometheus node_exporter grafana
```

## Step 1: Start node_exporter

```bash
# Start node_exporter with textfile collector
node_exporter --collector.textfile.directory=/var/tmp &
```

**Note:** The directory `/var/tmp` must match where Widelands writes metrics.

## Step 2: Configure Prometheus

Create `prometheus.yml`:

```yaml
global:
  scrape_interval: 30s

scrape_configs:
  - job_name: 'widelands'
    static_configs:
      - targets: ['localhost:9100']
```

Start Prometheus:

```bash
prometheus --config.file=prometheus.yml &
```

## Step 3: Run Widelands with Metrics Export

```bash
./widelands --prometheus-export=/var/tmp/widelands.prom
```

Start a game and play! Metrics are exported every 30 seconds.

## Step 4: Verify Metrics

```bash
# Check metrics file
cat /var/tmp/widelands.prom

# Check node_exporter is serving metrics
curl http://localhost:9100/metrics | grep widelands

# Check Prometheus is scraping
curl http://localhost:9090/api/v1/targets
```

You should see output like:

```
# HELP widelands_player_land_size Territory size (number of fields owned)
# TYPE widelands_player_land_size gauge
widelands_player_land_size{player="1"} 245
widelands_player_land_size{player="2"} 198
...
```

## Step 5: Query Metrics (Prometheus UI)

Open http://localhost:9090 and try these queries:

```promql
# Territory comparison
widelands_player_land_size

# Productivity percentage
widelands_player_productivity / 100

# Production rate (items/min)
rate(widelands_ware_produced_total{ware="log"}[5m]) * 60

# Resource deficit detection
rate(widelands_ware_consumed_total[5m]) > rate(widelands_ware_produced_total[5m])
```

## Step 6: Import Grafana Dashboard (Optional)

1. Start Grafana:
   ```bash
   brew services start grafana
   ```

2. Open http://localhost:3000 (default login: admin/admin)

3. Add Prometheus data source:
   - Configuration → Data Sources → Add data source
   - Select Prometheus
   - URL: `http://localhost:9090`
   - Save & Test

4. Import dashboard:
   - Dashboards → Import
   - Upload `grafana_dashboard_widelands.json`
   - Select Prometheus data source
   - Import

You now have a complete monitoring dashboard! 🎉

## Available Metrics

| Category | Metrics | Description |
|----------|---------|-------------|
| **Economy** | land_size, nr_buildings, nr_workers, nr_wares, productivity | Economic performance |
| **Military** | military_strength, kills, casualties, sites_lost/defeated | Combat statistics |
| **Naval** | nr_ships, naval_victories, naval_losses | Naval warfare |
| **Resources** | ware_stock, ware_produced_total, ware_consumed_total | Per-ware inventory & flows |
| **Workers** | worker_stock | Per-worker type counts |

All metrics include `player` label (1-8) for multi-player comparison.

## Example Use Cases

### Monitor Resource Shortages

```promql
# Show wares with stock below 10
widelands_ware_stock < 10

# Alert on negative production balance
(rate(widelands_ware_produced_total[5m]) - rate(widelands_ware_consumed_total[5m])) < 0
```

### Compare Players

```promql
# Rank players by territory
sort_desc(widelands_player_land_size)

# Player with best K/D ratio
topk(1, widelands_player_kills_total / widelands_player_casualties_total)
```

### Economic Analysis

```promql
# Total economy size
widelands_player_nr_buildings + widelands_player_nr_workers + (widelands_player_land_size / 100)

# Production efficiency
rate(widelands_ware_produced_total[5m]) / widelands_player_nr_buildings
```

## Troubleshooting

### No metrics appearing?

```bash
# 1. Check Widelands is writing the file
ls -lh /var/tmp/widelands.prom

# 2. Check file is valid Prometheus format
head -20 /var/tmp/widelands.prom

# 3. Check node_exporter is reading it
curl http://localhost:9100/metrics | grep widelands_exporter_up

# 4. Check Prometheus targets
open http://localhost:9090/targets
```

### Metrics stop updating?

- Widelands only exports during active gameplay
- Exports pause when game is paused
- Check that game time is advancing

### Wrong file path?

The path in `--prometheus-export` must match:
- The textfile collector directory for node_exporter
- Write permissions for Widelands process

## Next Steps

- Read full documentation: `doc/prometheus_exporter.md`
- Explore Grafana dashboard customization
- Set up alerting for resource shortages
- Create custom queries for your playstyle

## Stopping Services

```bash
# Stop Prometheus (Ctrl+C or)
pkill prometheus

# Stop node_exporter
pkill node_exporter

# Stop Grafana
brew services stop grafana
```

## Performance Impact

- Metrics export: <10ms every 30 seconds
- File size: ~50-200 KB depending on game complexity
- No impact on gameplay performance

Happy monitoring! 🎮📊
