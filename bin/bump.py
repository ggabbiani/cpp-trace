import argparse

parser = argparse.ArgumentParser(description='Bump version on remote git origin.')

# switch
parser.add_argument('--verbose', action='store_true', help='guess what ...')
parser.add_argument('--dry-run', action='store_true', help='no concrete modification performed on GIT repo. (default false)')
parser.add_argument('--major', action='store_true', help='auto increment current major release number')
parser.add_argument('--minor', action='store_true', help='auto increment current minor release number')
  parser.add_argument('--patch', action='store_true', help='auto increment current patch release number', default=True)

# positionals
parser.add_argument('version', help='version formatted according to Semantic Versioning v2.0.0')

args = parser.parse_args()

print("patch", args.patch)