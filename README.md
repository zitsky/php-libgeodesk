# PHP LibGeoDesk Extension

PHP 8+ extension for working with the [libgeodesk](https://github.com/clarisma/libgeodesk) library - a fast and efficient geospatial database for OpenStreetMap data.

## Description

PHP LibGeoDesk is a PHP extension that provides an object-oriented interface for working with the libgeodesk library. The extension allows you to perform fast spatial queries on OpenStreetMap data stored in GOL (Geo-Object Library) format.

### Key Features

- ✅ Fast OSM object search by tags and spatial criteria
- ✅ Filtering by area (within) and distance (maxMetersFromLonLat)
- ✅ Working with nodes, ways, relations, and areas
- ✅ Access to object geometry (coordinates, bounds, length, area)
- ✅ Iteration over query results via `foreach`
- ✅ Support for spatial indexes for efficient queries

### What is libgeodesk?

[libgeodesk](https://github.com/clarisma/libgeodesk) is a high-performance C++ library for working with OpenStreetMap data. It uses its own GOL (Geo-Object Library) format, which provides:

- **Compact storage**: data takes significantly less space than standard OSM formats
- **Fast queries**: optimized indexes for spatial search
- **Efficient memory**: minimal RAM usage when working with large datasets

## Requirements

- PHP 8.0 or higher with header files (php-dev)
- C++20 compiler (GCC 10+, Clang 10+, MSVC 2019+)
- CMake 3.14 or higher
- pkg-config
- Git (for cloning repository and submodules)

## Installation

### Method 1: Via PIE (PHP Installer for Extensions) - Recommended

PIE is a modern tool for installing PHP extensions, developed by the PHP team to replace the outdated PECL.

**Requirements:** PHP 8.1 or higher

#### Installing PIE

```bash
# Download the latest version
wget https://github.com/php/pie/releases/latest/download/pie.phar

# Make executable
chmod +x pie.phar

# Move to PATH
sudo mv pie.phar /usr/local/bin/pie

# Verify installation
pie --version
```

#### Installing libgeodesk extension

**From Git repository:**

```bash
# Clone the repository
git clone https://github.com/zitsky/php-libgeodesk.git
cd php-libgeodesk

# Initialize git submodules
git submodule update --init --recursive

# Install via PIE
pie install .
```

**From remote repository (after publication):**

```bash
pie install zitsky/libgeodesk
```

PIE automatically:
- ✅ Checks dependencies and requirements
- ✅ Initializes git submodules
- ✅ Compiles and installs the extension
- ✅ Adds the extension to php.ini

**Detailed instructions:** see [PIE.md](PIE.md)

### Method 2: Via PECL (PHP Extension Community Library)

PECL is the traditional way to install PHP extensions. Suitable for PHP 8.0+.

#### Installation from source

```bash
# Clone the repository
git clone https://github.com/zitsky/php-libgeodesk.git
cd php-libgeodesk

# Initialize git submodules
git submodule update --init --recursive

# Or use the dependency preparation script
bash scripts/prepare-deps.sh

# Initialize the extension
phpize

# Configure build
./configure --enable-libgeodesk

# Build
make -j$(nproc)

# Install
sudo make install
```

#### Installation via pecl install (after publication in PECL)

```bash
sudo pecl install libgeodesk
```

#### PHP Configuration

After installation, add the extension to `php.ini`:

```ini
extension=libgeodesk.so
```

Or create a separate INI file:

```bash
# Linux (Debian/Ubuntu)
echo "extension=libgeodesk.so" | sudo tee /etc/php/8.2/mods-available/libgeodesk.ini
sudo phpenmod libgeodesk

# macOS
echo "extension=libgeodesk.so" >> /usr/local/etc/php/8.2/php.ini
```

**Detailed instructions:** see [PECL.md](PECL.md)

### Verification

After installation, verify that the extension is loaded:

```bash
php -m | grep libgeodesk
php --ri libgeodesk
```

## Data Preparation

Before use, you need to create a GOL file from OSM data:

```bash
# Install GOL Tool (requires Java 16+)
# Download from https://github.com/clarisma/libgeodesk/releases

# Create GOL from PBF file
gol build switzerland switzerland-latest.osm.pbf
```

This will create a `switzerland.gol` file that can be used in PHP code.

## Usage

### Basic Example

```php
<?php
use Zitsky\GeoDesk\Features;

// Open GOL file (without .gol extension)
$features = new Features("switzerland");

// Find Zurich
$zurich = $features->query("a[boundary=administrative][admin_level=8][name:en=Zurich]")->one();

if ($zurich) {
    echo "Found: " . $zurich->tag("name") . "\n";
    
    // Find all pubs
    $pubs = $features->query("na[amenity=pub]");
    
    // Find pubs in Zurich
    foreach ($pubs->within($zurich) as $pub) {
        echo "  - " . $pub->tag("name") . "\n";
    }
}
```

### API Reference

#### Class `Zitsky\GeoDesk\Features`

Main class for working with GOL files.

**Methods:**
- `__construct(string $path)` - open GOL file
- `query(string $queryString): Zitsky\GeoDesk\Query` - execute query

#### Class `Zitsky\GeoDesk\Query`

Query result, supports iteration via `foreach` (implements `IteratorAggregate`).

**Methods:**
- `one(): ?Zitsky\GeoDesk\Feature` - get one result (throws exception if not found)
- `first(): ?Zitsky\GeoDesk\Feature` - get first result
- `count(): int` - number of results
- `toArray(): array` - convert to array
- `within(Zitsky\GeoDesk\Feature $feature): Zitsky\GeoDesk\Query` - filter by area
- `maxMetersFromLonLat(float $meters, float $lon, float $lat): Zitsky\GeoDesk\Query` - filter by distance

#### Class `Zitsky\GeoDesk\Feature`

Represents an OSM object (node, way, area).

**Methods:**
- `tag(string $key): ?string` - get tag value
- `tags(): array` - get all tags
- `id(): int` - object ID
- `type(): string` - type ('n', 'w', 'r', 'a')
- `isNode(): bool` - is a node
- `isWay(): bool` - is a way
- `isRelation(): bool` - is a relation
- `isArea(): bool` - is an area
- `nodes(?string $query): array` - get nodes (for ways/areas)
- `parents(?string $query): array` - get parent objects
- `geometry(): array` - get geometry (GeoJSON-like)
- `length(): float` - length (for ways)
- `area(): float` - area (for areas)
- `lon(): ?float` - longitude (for nodes)
- `lat(): ?float` - latitude (for nodes)
- `bounds(): array` - object bounds

#### Class `Zitsky\GeoDesk\Relation`

Inherits from `Zitsky\GeoDesk\Feature`, represents an OSM relation.

**Methods:**
- `members(?string $query): array` - get relation members
- `roles(): array` - get member roles

## Examples

### Finding cinemas within 500 meters

```php
$cinemas = $features->query("na[amenity=cinema]")
    ->maxMetersFromLonLat(500, 8.5417, 47.3769);

foreach ($cinemas as $cinema) {
    echo $cinema->tag("name") . "\n";
}
```

### Finding bus routes through a street

```php
foreach ($street->parents("[route=bus]") as $route) {
    echo $route->tag("ref") . " from " . $route->tag("from") . " to " . $route->tag("to") . "\n";
}
```

### Finding all buildings with entrances

```php
$buildings = $features->query("a[building]");
$entrances = $features->query("n[entrance]");

foreach ($buildings as $building) {
    $buildingEntrances = $entrances->within($building);
    if ($buildingEntrances->count() > 0) {
        echo "Building " . $building->tag("name") . " has " . $buildingEntrances->count() . " entrances\n";
    }
}
```

## Credits

This extension uses the following libraries:

- **[libgeodesk](https://github.com/clarisma/libgeodesk)** - fast and efficient geospatial database for OpenStreetMap data
  - License: LGPL-3.0
  - Author: Clarisma GmbH
  
- **[PHP-CPP](https://github.com/CopernicaMarketingSoftware/PHP-CPP)** - library for creating PHP extensions in C++
  - License: Apache-2.0
  - Author: Copernica Marketing Software

## Used Repositories

- **Main repository:** [zitsky/php-libgeodesk](https://github.com/zitsky/php-libgeodesk)
- **libgeodesk:** [clarisma/libgeodesk](https://github.com/clarisma/libgeodesk)
- **PHP-CPP:** [CopernicaMarketingSoftware/PHP-CPP](https://github.com/CopernicaMarketingSoftware/PHP-CPP)
- **PIE:** [php/pie](https://github.com/php/pie)

## License

LGPL-3.0-only

## Additional Documentation

- [Installation via PECL](PECL.md)
- [Installation via PIE](PIE.md)
- [Detailed installation instructions](INSTALL.md)

## Support

If you encounter problems or have questions:

1. Check the [installation documentation](INSTALL.md)
2. Review [usage examples](examples/)
3. Create an issue in the [GitHub repository](https://github.com/zitsky/php-libgeodesk/issues)
