function PlotVonMisesStress(ele, x, y, z, Sr, U)
% PlotVonMisesStress - 可視化 von Mises stress 與最大位移點
%   ele - 元素連接矩陣
%   x, y, z - 節點座標
%   Sr - 每個元素的 stress (每列為 [σx, σy, τxy])
%   U - 全域位移向量

    No_nodes = length(x);
    no_ele = size(ele, 1);

    % 1. Extract stress components
    sigma_x = Sr(:,1);
    sigma_y = Sr(:,2);
    tau_xy  = Sr(:,3);

    % 2. Compute von Mises stress per element
    von_mises = sqrt(sigma_x.^2 - sigma_x.*sigma_y + sigma_y.^2 + 3*tau_xy.^2);

    % 3. Average von Mises stress to nodes
    nodal_von = zeros(No_nodes, 1);
    count = zeros(No_nodes, 1);
    for i = 1:no_ele
        ids = ele(i,:);
        v = von_mises(i);
        nodal_von(ids) = nodal_von(ids) + v;
        count(ids) = count(ids) + 1;
    end
    nodal_von = nodal_von ./ count;

    % 4. Plot using trisurf
    figure;
    trisurf(ele, x, y, z, nodal_von, 'EdgeColor', 'none');
    view(2); axis equal; colorbar;
    colormap turbo;
    caxis([0 1e10]);  % 可自行修改顏色範圍
    title('Von Mises Stress Distribution (MPa)');
    xlabel('x (m)'); ylabel('y (m)');

    % 5. Calculate and annotate max displacement
    U_x = U(1:2:end);
    U_y = U(2:2:end);
    U_mag = sqrt(U_x.^2 + U_y.^2);
    [max_disp, max_idx] = max(U_mag);

    hold on;
    plot3(x(max_idx), y(max_idx), z(max_idx)+1.0, 'ko', 'MarkerSize', 8, 'LineWidth', 1.5);
    text(x(max_idx), y(max_idx), z(max_idx)+1.0, sprintf('\\leftarrow Max Displ: %.2e m', max_disp), ...
        'FontSize', 10, 'Color', 'k');

    fprintf('Max displacement = %.6e m at node %d\n', max_disp, max_idx);
end
