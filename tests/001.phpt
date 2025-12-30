--TEST--
libgeodesk extension basic test
--SKIPIF--
<?php
if (!extension_loaded('libgeodesk')) {
    die('skip libgeodesk extension not loaded');
}
?>
--FILE--
<?php
echo "Testing libgeodesk extension...\n";

// Проверка наличия классов
if (class_exists('Zitsky\GeoDesk\Features')) {
    echo "✓ Zitsky\\GeoDesk\\Features class exists\n";
} else {
    echo "✗ Zitsky\\GeoDesk\\Features class NOT found\n";
}

if (class_exists('Zitsky\GeoDesk\Query')) {
    echo "✓ Zitsky\\GeoDesk\\Query class exists\n";
} else {
    echo "✗ Zitsky\\GeoDesk\\Query class NOT found\n";
}

if (class_exists('Zitsky\GeoDesk\Feature')) {
    echo "✓ Zitsky\\GeoDesk\\Feature class exists\n";
} else {
    echo "✗ Zitsky\\GeoDesk\\Feature class NOT found\n";
}

if (class_exists('Zitsky\GeoDesk\Relation')) {
    echo "✓ Zitsky\\GeoDesk\\Relation class exists\n";
} else {
    echo "✗ Zitsky\\GeoDesk\\Relation class NOT found\n";
}

echo "Extension loaded: " . (extension_loaded('libgeodesk') ? 'yes' : 'no') . "\n";
?>
--EXPECT--
Testing libgeodesk extension...
✓ Zitsky\GeoDesk\Features class exists
✓ Zitsky\GeoDesk\Query class exists
✓ Zitsky\GeoDesk\Feature class exists
✓ Zitsky\GeoDesk\Relation class exists
Extension loaded: yes

