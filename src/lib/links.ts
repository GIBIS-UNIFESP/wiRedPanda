const organization = 'https://github.com/GIBIS-UNIFESP';
const repository = `${organization}/wiRedPanda`;

/** The other websites this one links to. */
export const links = {
  organization,
  repository,
  releases: `${repository}/releases`,
  unifesp: 'https://www.unifesp.br/',
} as const;
