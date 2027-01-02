-- -*- mode: haskell; coding: utf-8-unix; -*-
--  cbor: Utilities for decoding Concise Binary Object Representation
--  Copyright (C) 2025, 2026 GLVI Gesellschaft für Luftverkehrsinformatik mbH.
--
--  This program is free software: you can redistribute it and/or modify
--  it under the terms of the GNU General Public License as published by
--  the Free Software Foundation, either version 3 of the License, or (at
--  your option) any later version.
--
--  This program is distributed in the hope that it will be useful, but
--  WITHOUT ANY WARRANTY; without even the implied warranty of
--  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU
--  General Public License for more details.
--
--  You should have received a copy of the GNU General Public License
--  along with this program. If not, see <https://www.gnu.org/licenses/>.
module Autogen (Options(..), defaultOptions, run) where
import Data.Maybe (fromJust)
import Development.Shake (Action, CmdOption(Cwd, FileStdin), cmd_, getEnvWithDefault)
import Development.Shake.FilePath (FilePath)

data Options = Options
  { basename :: Maybe String    -- translates to "-b basename"
  , tmplfile :: Maybe FilePath  -- translates to "-T tmplfile"
  , tmpldirs :: [FilePath]      -- translates to "-L tmpldir1 -L tmpldir2 ..."
  , outdir   :: Maybe FilePath  -- translates to "(cd outdir; autogen ...)"
  } deriving (Show)

defaultOptions = Options
  { basename = Nothing
  , tmplfile = Nothing
  , tmpldirs = []
  , outdir   = Nothing
  }

-- | Returns the value of the environment variable `AUTOGEN`
-- Defaults to `"autogen"`
getEnvAUTOGEN :: Action String
getEnvAUTOGEN = getEnvWithDefault "autogen" "AUTOGEN"

{- | Runs autogen with the specified options and definitions.

By default assumes that the executable is `autogen`, and that it is in
the current path. This behaviour can be overridden with environment
variables, see below.

The following environment variables control the behaviour of this
function:

[`AUTOGEN`]: Holds the name or path of the GNU autogen executable.

             If the variable holds an absolute path, it is resolved
             directly to the executable at that path.

             If the variable holds a relative path, then this will be
             resolved relative to the current working directory.

             If the variable holds just a name, then this will be
             looked for in the current search paths.

[`PATH`]:    Holds the search path for executables.

             This variable can hold multiple search paths, separated
             by a platform-specific character, see
             `searchPathSeparator`.
-}
run :: Options   -- Options to invoke `autogen` with
    -> FilePath  -- Definitions
    -> Action ()
run opts def = do
  envAUTOGEN <- getEnvAUTOGEN
  let outDir       = fromJust $ outdir opts
  let tmplFile     = fromJust $ tmplfile opts
  let optsBaseName = case basename opts of Nothing -> []; Just basename -> ["-b", basename]
  let optsTmplFile = ["-T", tmplFile]
  let optsTmplDirs = concat [ ["-L", tmplDir] | tmplDir <- tmpldirs opts ]
  cmd_ (FileStdin def) (Cwd outDir) $
    [envAUTOGEN] ++ optsBaseName ++ optsTmplFile ++ optsTmplDirs ++ ["--writable"]
