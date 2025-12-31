filename = "Brake_Mesh_Export.mphtxt";
S = readlines(filename);

No_nodes = 13964;         % 節點數量
nodes_start = 3;          % 節點開始的行號（從你原本 code 抄過來）

x = zeros(No_nodes, 1);
y = zeros(No_nodes, 1);
Fixed_x = zeros(No_nodes, 1);
Fixed_y = zeros(No_nodes, 1);

for i = 1:No_nodes
    temp = sscanf(S(nodes_start + i), '%f\n');
    x(i) = temp(1) / 1000;   % 轉成公尺
    y(i) = temp(2) / 1000;
    % 判斷是否固定（半徑 < 21 mm）
    radius = sqrt(temp(1).^2 + temp(2).^2);
    if (radius < 21)
        Fixed_x(i) = 1;
        Fixed_y(i) = 1;
    else
        Fixed_x(i) = 0;
        Fixed_y(i) = 0;
    end
end

no_ele = 25946;            % 元素數量
tri_start = 13968;         % 元素開始的行號
ele = zeros(no_ele, 3);

for i = 1:no_ele
    temp = sscanf(S(tri_start + i), '%f\n');
    ele(i, :) = temp(:)' + 1;    % idx + 1
end

save('AllResults.mat', 'x', 'y', 'ele', 'Fixed_x', 'Fixed_y');
disp('x, y, ele, Fixed_x, Fixed_y 已儲存到 AllResults.mat！');
