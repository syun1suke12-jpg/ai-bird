void onDecorate(CCObject*) {
    if (!m_editor || !m_editor->m_editorLayer) {
        m_status->setString("EDITOR NOT FOUND");
        return;
    }

    auto objects = m_editor->m_editorLayer->m_objects;

    if (!objects || objects->count() == 0) {
        m_status->setString("NO OBJECTS FOUND");
        return;
    }

    // レベルの長さを調べる
    float maxX = 0.f;

    for (unsigned int i = 0; i < objects->count(); i++) {
        auto obj = static_cast<GameObject*>(
            objects->objectAtIndex(i)
        );

        if (obj) {
            maxX = std::max(maxX, obj->getPositionX());
        }
    }

    // ビルの中心位置
    float centerX = maxX * 0.5f;

    if (centerX < 300.f)
        centerX = 300.f;

    int added = 0;

    // オブジェクトを安全に追加する関数
    auto add = [&](int id, float x, float y,
                   float scale, ccColor3B color,
                   int opacity, float rotation = 0.f) {

        auto obj = m_editor->createObject(
            id, {x, y}
        );

        if (!obj)
            return;

        obj->m_isNoTouch = true;
        obj->setColor(color);
        obj->setOpacity(opacity);
        obj->setScale(scale);
        obj->setRotation(rotation);

        added++;
    };

    // ビル本体
    ccColor3B buildingColor = {18, 32, 70};

    // 6列 × 6段のビル構造
    for (int row = 0; row < 6; row++) {
        for (int col = 0; col < 6; col++) {

            float x = centerX + (col - 2.5f) * 30.f;
            float y = 105.f + row * 30.f;

            add(
                1, x, y,
                1.0f,
                buildingColor,
                240
            );
        }
    }

    // 外側のネオン枠
    ccColor3B cyan = {40, 220, 255};

    for (int col = 0; col < 6; col++) {
        float x = centerX + (col - 2.5f) * 30.f;

        add(467, x, 105.f, 1.0f, cyan, 220);
        add(467, x, 255.f, 1.0f, cyan, 220);
    }

    for (int row = 1; row < 5; row++) {
        float y = 105.f + row * 30.f;

        add(467, centerX - 75.f, y, 1.0f, cyan, 220);
        add(467, centerX + 75.f, y, 1.0f, cyan, 220);
    }

    // 窓の装飾
    ccColor3B pink = {255, 55, 190};

    for (int row = 1; row < 5; row++) {
        for (int col = 1; col < 5; col++) {

            if ((row + col) % 2 == 0)
                continue;

            float x = centerX + (col - 2.5f) * 30.f;
            float y = 105.f + row * 30.f;

            ccColor3B windowColor =
                (col % 2 == 0) ? cyan : pink;

            add(
                467, x, y,
                0.55f,
                windowColor,
                255
            );
        }
    }

    // 屋上の発光ライン
    add(
        503,
        centerX,
        285.f,
        1.2f,
        cyan,
        255
    );

    // 屋上アンテナ
    add(
        503,
        centerX - 45.f,
        300.f,
        0.8f,
        pink,
        240,
        90.f
    );

    add(
        503,
        centerX + 45.f,
        300.f,
        0.8f,
        cyan,
        240,
        90.f
    );

    std::string result =
        "BUILDING CREATED: " + std::to_string(added);

    m_status->setString(result.c_str());
}
