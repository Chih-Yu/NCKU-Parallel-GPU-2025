function S = Calc_Stress(E, NU, x1, y1, x2, y2, x3, y3, thickness, U_local)
    % Calc_Stress - 計算三角形單元中的應力向量
    % 
    % 輸入：
    % E        - 彈性模數
    % NU       - 泊松比
    % x1, y1   - 節點 1 的座標
    % x2, y2   - 節點 2 的座標
    % x3, y3   - 節點 3 的座標
    % thickness- 厚度 (未實際使用，可擴展為 3D 分析)
    % U_local  - 該單元的位移向量 (6x1)
    %
    % 輸出：
    % S - 應力向量 (σx, σy, τxy)

    % 計算面積
    A = 0.5 * abs(x1 * (y2 - y3) + x2 * (y3 - y1) + x3 * (y1 - y2));

    % 形狀函數導數矩陣 B
    b1 = y2 - y3;
    b2 = y3 - y1;
    b3 = y1 - y2;
    c1 = x3 - x2;
    c2 = x1 - x3;
    c3 = x2 - x1;

    B = (1 / (2 * A)) * [b1, 0, b2, 0, b3, 0;
                         0, c1, 0, c2, 0, c3;
                         c1, b1, c2, b2, c3, b3];

    % 材料剛度矩陣 D (平面應力假設)
    D = (E / (1 - NU^2)) * [1, NU, 0;
                            NU, 1, 0;
                            0, 0, (1 - NU) / 2];

    % 計算應力： S = D * B * U_local
    S = D * B * U_local;
end
