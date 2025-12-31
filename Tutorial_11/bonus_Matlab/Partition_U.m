function [U] = Partition_U(u, Fixed_x, Fixed_y)
    No_nodes = length(Fixed_x);
    U = zeros(2 * No_nodes, 1);  % 全域位移向量初始化，全補0
    num_free_dof = sum(Fixed_x == 0) + sum(Fixed_y == 0)
    u_index = 1;
    for i = 1:1:No_nodes
        if Fixed_x(i) == 0  % x方向自由，從 u 拿數值塞回 U
            U(2*i - 1) = u(u_index);
            u_index = u_index + 1;
        end
        % 固定點 x 方向：U 位置保持 0
        if Fixed_y(i) == 0  % y方向自由，從 u 拿數值塞回 U
            U(2*i) = u(u_index);
            u_index = u_index + 1;
        end
        % 固定點 y 方向：U 位置保持 0
    end
end
