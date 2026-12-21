SELECT
    g.title,
    COUNT(*) AS copies_count,
    STRING_AGG(p.name, ', ' ORDER BY p.name) AS platforms
FROM games g
JOIN platforms p ON p.id = g.platform_id
GROUP BY g.title
HAVING COUNT(*) > 1
ORDER BY copies_count DESC, g.title;
