<?php
/**
 * Пример: Найти автобусные маршруты через улицу
 */

use Zitsky\GeoDesk\Features;

$features = new Features("switzerland");

// Найти улицу (пример)
$street = $features->query("w[highway=residential][name]")->first();

if (!$street) {
    die("No street found\n");
}

echo "Street: " . $street->tag("name") . "\n\n";

// Найти автобусные маршруты через эту улицу
$routes = $street->parents("[route=bus]");

echo "Bus routes:\n";
foreach ($routes as $route) {
    echo "  - " . $route->tag("ref");
    if ($route->tag("from")) {
        echo " from " . $route->tag("from");
    }
    if ($route->tag("to")) {
        echo " to " . $route->tag("to");
    }
    echo "\n";
}

