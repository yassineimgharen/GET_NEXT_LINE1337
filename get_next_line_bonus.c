/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaimghar <yaimghar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/09 10:59:47 by yaimghar          #+#    #+#             */
/*   Updated: 2025/11/10 15:47:58 by yaimghar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*fill_buffer(int fd, char *buf, char *remain_from_line)
{
	int		full_buffer;
	char	*tmp;

	full_buffer = 1;
	while (full_buffer > 0)
	{
		full_buffer = read(fd, buf, BUFFER_SIZE);
		if (full_buffer == -1)
		{
			free(remain_from_line);
			return (NULL);
		}
		else if (full_buffer == 0)
			break ;
		buf[full_buffer] = '\0';
		if (!remain_from_line)
			remain_from_line = ft_strdup("");
		tmp = remain_from_line;
		remain_from_line = ft_strjoin(tmp, buf);
		free(tmp);
		tmp = NULL;
		if (ft_strchr(remain_from_line, '\n'))
			break ;
	}
	return (remain_from_line);
}

static char	*extract_remain(char *whole_line)
{
	int		i;
	char	*remain;

	i = 0;
	while (whole_line[i] != '\n' && whole_line[i] != '\0')
		i++;
	if (whole_line[i] == '\0' || whole_line[i + 1] == '\0')
		return (NULL);
	remain = ft_substr(whole_line, i + 1, ft_strlen(whole_line) - i);
	whole_line[i + 1] = '\0';
	return (remain);
}

char	*get_next_line(int fd)
{
	static char	*remain_from_line[1024];
	char		*buf;
	char		*line;

	if (fd < 0 || fd > 1024 || BUFFER_SIZE < 0 || read(fd, NULL, 0) < 0)
		return (NULL);
	buf = malloc(BUFFER_SIZE + 1);
	if (!buf)
		return (NULL);
	line = fill_buffer(fd, buf, remain_from_line[fd]);
	if (!line)
		return (free(buf), NULL);
	free(buf);
	buf = NULL;
	remain_from_line[fd] = extract_remain(line);
	return (line);
}

// int	main(void)
// {
// 	int fd;
// 	fd = open("fileone.txt", O_CREAT, O_RDONLY);
// 	int fd2 = open("filetwo.txt", O_CREAT, O_RDONLY);
// 	int fd3 = open("filethree.txt", O_CREAT, O_RDONLY);

// 	char *nextline;
// 	// while ((nextline = get_next_line(3)))
// 	// {
// 	// 	printf("%s\n", nextline);
// 	// 	free(nextline);
// 	// }
// 	printf("%s", get_next_line(fd));
// 	printf("%s", get_next_line(fd));
// 	// printf("%s", get_next_line(fd2));
// 	printf("%s", get_next_line(fd2));
// 	printf("%s", get_next_line(fd3));
// 	printf("%s", get_next_line(fd));

// 	// char *str = "casablancetodsssffccccscc\nyass";
// 	// printf("%s\n", ft_remain_chars(str));
// 	return (0);
// }