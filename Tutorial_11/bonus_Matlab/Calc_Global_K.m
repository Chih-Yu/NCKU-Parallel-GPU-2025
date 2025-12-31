function K = Calc_Global_K(K, k, n1, n2, n3)
    % Assemble local stiffness matrix k into global matrix K
    index = [2 * n1 - 1, 2 * n1, 2 * n2 - 1, 2 * n2, 2 * n3 - 1, 2 * n3];
    for i = 1:6
        for j = 1:6
            K(index(i), index(j)) = K(index(i), index(j)) + k(i, j);
        end
    end
end